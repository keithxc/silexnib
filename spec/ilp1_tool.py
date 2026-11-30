#!/usr/bin/env python3
"""
Zero-dependency Python 3 reference codec, validator, CRDT merger, and exporter
for the open SilexNib ILP1 (*.ilp) and Silex Notebook (*.snb/) handwriting formats.

License: CC0 1.0 Universal (Public Domain) — free to copy, modify, and embed
in any open-source or commercial application for format interoperability.
"""

from __future__ import annotations

import dataclasses
import gzip
import html
import json
import math
import os
import struct
import sys
import tempfile
import time
import uuid
from pathlib import Path
from typing import Dict, List, Optional, Tuple

PAPER_STYLES = {0: "Grid", 1: "Ruled", 2: "Dotted", 3: "Blank"}
PAPER_STYLE_NAMES = {"grid": 0, "ruled": 1, "dotted": 2, "blank": 3}
PAPER_PRESETS = {
    "A5": (420.0, 595.0),
    "B5": (499.0, 709.0),
    "A4": (595.0, 842.0),
    "iPad3x4": (768.0, 1024.0),
}

HEADER_FMT = "<4sIffIIIIII"
HEADER_SIZE = struct.calcsize(HEADER_FMT)  # 40 bytes
STROKE_HDR_FMT = "<QQQIfIffQI"
STROKE_HDR_SIZE = struct.calcsize(STROKE_HDR_FMT)  # 56 bytes
POINT_FMT = "<fff"
POINT_SIZE = struct.calcsize(POINT_FMT)  # 12 bytes
TEXT_HDR_FMT = "<QQQffffII"
TEXT_HDR_SIZE = struct.calcsize(TEXT_HDR_FMT)  # 48 bytes
TOMB_FMT = "<QQQ"
TOMB_SIZE = struct.calcsize(TOMB_FMT)  # 24 bytes

MAX_STROKES = 500_000
MAX_POINTS_PER_STROKE = 500_000
MAX_TOTAL_POINTS = 2_000_000
MAX_TEXT_BLOCKS = 100_000
MAX_TEXT_BYTES = 4 * 1024 * 1024
MAX_TOTAL_TEXT_BYTES = 16 * 1024 * 1024
MAX_TOMBSTONES = 500_000
MIN_PAGE_PT = 32.0
MAX_PAGE_PT = 8192.0
MAX_COORD_ABS = 100_000.0
MAX_PAGES = 16_384


def _clamp(v: float, lo: float, hi: float) -> float:
    return lo if v < lo else (hi if v > hi else v)


def is_safe_page_rel_file(rel: str) -> bool:
    if not isinstance(rel, str) or not rel.startswith("pages/") or len(rel) <= 10:
        return False
    name = rel[6:]
    if name in ("", ".", "..") or ".." in name:
        return False
    if any(ch in ("/", "\\") or ord(ch) < 0x20 or ord(ch) == 0x7F for ch in name):
        return False
    return name.lower().endswith(".ilp")


def resolve_safe_page_path(bundle_dir: Path, rel: str) -> Path:
    if not is_safe_page_rel_file(rel):
        raise ValueError(f"Unsafe page relative path: {rel!r}")
    root_canon = bundle_dir.resolve()
    pages_dir = root_canon / "pages"
    if pages_dir.is_symlink():
        raise ValueError("Symlinked pages/ directory is forbidden")
    target = bundle_dir / rel
    if target.is_symlink():
        raise ValueError(f"Symlinked page file is forbidden: {rel!r}")
    resolved = target.resolve()
    try:
        resolved.relative_to(pages_dir)
    except ValueError as exc:
        raise ValueError(f"Page path escapes notebook bundle: {rel!r}") from exc
    return resolved


@dataclasses.dataclass
class InkStroke:
    id_high: int
    id_low: int
    created_hlc_ms: int
    argb_color: int
    base_width_pt: float
    flags: int
    offset_x: float
    offset_y: float
    offset_updated_hlc_ms: int
    points: List[Tuple[float, float, float]]


@dataclasses.dataclass
class InkTextBlock:
    id_high: int
    id_low: int
    updated_hlc_ms: int
    x: float
    y: float
    width: float
    font_size_pt: float
    argb_color: int
    text: str


@dataclasses.dataclass
class InkTombstone:
    target_id_high: int
    target_id_low: int
    deleted_hlc_ms: int


@dataclasses.dataclass
class InkLeafPage:
    page_width_pt: float = 420.0
    page_height_pt: float = 595.0
    paper_style: int = 0
    bg_argb: int = 0xFFFAF8F3
    strokes: List[InkStroke] = dataclasses.field(default_factory=list)
    text_blocks: List[InkTextBlock] = dataclasses.field(default_factory=list)
    tombstones: List[InkTombstone] = dataclasses.field(default_factory=list)

    @classmethod
    def from_bytes(cls, data: bytes) -> "InkLeafPage":
        n = len(data)
        if n < HEADER_SIZE:
            raise ValueError("Data shorter than 40-byte ILP1 header")
        magic, version, w, h, style, bg, s_cnt, t_cnt, m_cnt, _ = struct.unpack_from(HEADER_FMT, data, 0)
        if magic != b"ILP1" or version != 1:
            raise ValueError(f"Unsupported ILP header: magic={magic!r}, version={version}")
        if not (math.isfinite(w) and math.isfinite(h)) or not (MIN_PAGE_PT <= w <= MAX_PAGE_PT) or not (MIN_PAGE_PT <= h <= MAX_PAGE_PT):
            raise ValueError(f"Invalid page dimensions: {w}x{h}")
        if s_cnt > MAX_STROKES or t_cnt > MAX_TEXT_BLOCKS or m_cnt > MAX_TOMBSTONES:
            raise ValueError("ILP1 record count exceeds security limit")
        style = min(style, 3)
        pos = HEADER_SIZE

        total_points = 0
        strokes: List[InkStroke] = []
        for _ in range(s_cnt):
            if n - pos < STROKE_HDR_SIZE:
                raise ValueError("Truncated stroke header")
            id_hi, id_lo, hlc, col, bw, flags, ox, oy, o_hlc, p_cnt = struct.unpack_from(STROKE_HDR_FMT, data, pos)
            pos += STROKE_HDR_SIZE
            if not (math.isfinite(bw) and math.isfinite(ox) and math.isfinite(oy)) or abs(ox) > MAX_COORD_ABS or abs(oy) > MAX_COORD_ABS:
                raise ValueError("Invalid stroke float fields")
            bw = _clamp(bw, 0.1, 200.0)
            if p_cnt > MAX_POINTS_PER_STROKE or p_cnt > MAX_TOTAL_POINTS - total_points:
                raise ValueError("Stroke point count exceeds security limit")
            total_points += p_cnt
            need = p_cnt * POINT_SIZE
            if need > n - pos:
                raise ValueError("Truncated stroke points")
            pts: List[Tuple[float, float, float]] = []
            for i in range(p_cnt):
                px, py, pr = struct.unpack_from(POINT_FMT, data, pos + i * POINT_SIZE)
                if not (math.isfinite(px) and math.isfinite(py) and math.isfinite(pr)) or abs(px) > MAX_COORD_ABS or abs(py) > MAX_COORD_ABS:
                    raise ValueError("Invalid point float fields")
                pts.append((px, py, _clamp(pr, 0.0, 2.0)))
            pos += need
            strokes.append(InkStroke(id_hi, id_lo, hlc, col, bw, flags, ox, oy, o_hlc, pts))

        total_text_bytes = 0
        text_blocks: List[InkTextBlock] = []
        for _ in range(t_cnt):
            if n - pos < TEXT_HDR_SIZE:
                raise ValueError("Truncated text block header")
            id_hi, id_lo, hlc, x, y, width, fsize, col, utf8_len = struct.unpack_from(TEXT_HDR_FMT, data, pos)
            pos += TEXT_HDR_SIZE
            if not (math.isfinite(x) and math.isfinite(y) and math.isfinite(width) and math.isfinite(fsize)) or abs(x) > MAX_COORD_ABS or abs(y) > MAX_COORD_ABS:
                raise ValueError("Invalid text block float fields")
            width = _clamp(width, 16.0, 16384.0)
            fsize = _clamp(fsize, 4.0, 512.0)
            if utf8_len > MAX_TEXT_BYTES or utf8_len > MAX_TOTAL_TEXT_BYTES - total_text_bytes:
                raise ValueError("Text block length exceeds security limit")
            total_text_bytes += utf8_len
            if utf8_len > n - pos:
                raise ValueError("Truncated text block payload")
            text = data[pos : pos + utf8_len].decode("utf-8", errors="replace")
            pos += utf8_len
            text_blocks.append(InkTextBlock(id_hi, id_lo, hlc, x, y, width, fsize, col, text))

        if m_cnt * TOMB_SIZE > n - pos:
            raise ValueError("Truncated tombstones")
        tombstones: List[InkTombstone] = []
        for _ in range(m_cnt):
            t_hi, t_lo, d_hlc = struct.unpack_from(TOMB_FMT, data, pos)
            pos += TOMB_SIZE
            tombstones.append(InkTombstone(t_hi, t_lo, d_hlc))

        return cls(w, h, style, bg, strokes, text_blocks, tombstones)

    def to_bytes(self) -> bytes:
        chunks = [
            struct.pack(
                HEADER_FMT,
                b"ILP1",
                1,
                self.page_width_pt,
                self.page_height_pt,
                self.paper_style,
                self.bg_argb,
                len(self.strokes),
                len(self.text_blocks),
                len(self.tombstones),
                0,
            )
        ]
        for s in self.strokes:
            chunks.append(
                struct.pack(
                    STROKE_HDR_FMT,
                    s.id_high, s.id_low, s.created_hlc_ms, s.argb_color, s.base_width_pt,
                    s.flags, s.offset_x, s.offset_y, s.offset_updated_hlc_ms, len(s.points),
                )
            )
            for x, y, p in s.points:
                chunks.append(struct.pack(POINT_FMT, x, y, p))
        for tb in self.text_blocks:
            raw = tb.text.encode("utf-8")
            chunks.append(
                struct.pack(
                    TEXT_HDR_FMT,
                    tb.id_high, tb.id_low, tb.updated_hlc_ms, tb.x, tb.y, tb.width,
                    tb.font_size_pt, tb.argb_color, len(raw),
                )
            )
            chunks.append(raw)
        for tm in self.tombstones:
            chunks.append(struct.pack(TOMB_FMT, tm.target_id_high, tm.target_id_low, tm.deleted_hlc_ms))
        return b"".join(chunks)

    @classmethod
    def merge(cls, a: "InkLeafPage", b: "InkLeafPage") -> "InkLeafPage":
        tomb_map: Dict[Tuple[int, int], int] = {}
        for tm in (*a.tombstones, *b.tombstones):
            key = (tm.target_id_high, tm.target_id_low)
            tomb_map[key] = max(tomb_map.get(key, 0), tm.deleted_hlc_ms)

        stroke_map: Dict[Tuple[int, int], InkStroke] = {}
        for s in (*a.strokes, *b.strokes):
            key = (s.id_high, s.id_low)
            if key in tomb_map:
                continue
            cur = stroke_map.get(key)
            if cur is None:
                stroke_map[key] = dataclasses.replace(s, points=list(s.points))
            else:
                s_rank = (s.offset_updated_hlc_ms, s.offset_x, s.offset_y, s.base_width_pt, s.argb_color, len(s.points))
                c_rank = (cur.offset_updated_hlc_ms, cur.offset_x, cur.offset_y, cur.base_width_pt, cur.argb_color, len(cur.points))
                if s_rank > c_rank:
                    stroke_map[key] = dataclasses.replace(
                        cur,
                        offset_x=s.offset_x, offset_y=s.offset_y,
                        offset_updated_hlc_ms=s.offset_updated_hlc_ms,
                        argb_color=s.argb_color, base_width_pt=s.base_width_pt,
                        points=list(s.points),
                    )
        strokes = sorted(stroke_map.values(), key=lambda x: (x.created_hlc_ms, x.id_high, x.id_low))

        tb_map: Dict[Tuple[int, int], InkTextBlock] = {}
        for tb in (*a.text_blocks, *b.text_blocks):
            key = (tb.id_high, tb.id_low)
            if key in tomb_map and tomb_map[key] >= tb.updated_hlc_ms:
                continue
            cur = tb_map.get(key)
            if cur is None or (tb.updated_hlc_ms, len(tb.text.encode("utf-8")), tb.text, tb.argb_color) > (
                cur.updated_hlc_ms, len(cur.text.encode("utf-8")), cur.text, cur.argb_color
            ):
                tb_map[key] = dataclasses.replace(tb)
        tblocks = [tb_map[k] for k in sorted(tb_map.keys())]
        tombs = [InkTombstone(k[0], k[1], tomb_map[k]) for k in sorted(tomb_map.keys())]
        return cls(a.page_width_pt, a.page_height_pt, a.paper_style, a.bg_argb, strokes, tblocks, tombs)


def _argb_to_svg_rgba(argb: int) -> Tuple[str, float]:
    a = ((argb >> 24) & 0xFF) / 255.0
    r = (argb >> 16) & 0xFF
    g = (argb >> 8) & 0xFF
    b = argb & 0xFF
    return f"#{r:02x}{g:02x}{b:02x}", a


def page_to_svg(page: InkLeafPage) -> str:
    w, h = page.page_width_pt, page.page_height_pt
    bg_hex, _ = _argb_to_svg_rgba(page.bg_argb)
    parts = [
        f'<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 {w:.2f} {h:.2f}" width="{w:.2f}pt" height="{h:.2f}pt">',
        f'  <rect width="{w:.2f}" height="{h:.2f}" fill="{bg_hex}"/>',
    ]
    if page.paper_style == 0:  # Grid
        lines = []
        x = 20.0
        while x < w:
            lines.append(f'M{x:.1f} 0 V{h:.1f}')
            x += 20.0
        y = 20.0
        while y < h:
            lines.append(f'M0 {y:.1f} H{w:.1f}')
            y += 20.0
        parts.append(f'  <path d="{" ".join(lines)}" stroke="#d8d4cc" stroke-width="0.5" fill="none"/>')
    elif page.paper_style == 1:  # Ruled
        lines = []
        y = 48.0
        while y < h - 20.0:
            lines.append(f'M24 {y:.1f} H{w - 24:.1f}')
            y += 24.0
        parts.append(f'  <path d="{" ".join(lines)}" stroke="#d8d4cc" stroke-width="0.6" fill="none"/>')
    elif page.paper_style == 2:  # Dotted
        dots = []
        y = 20.0
        while y < h:
            x = 20.0
            while x < w:
                dots.append(f'<circle cx="{x:.1f}" cy="{y:.1f}" r="0.7" fill="#c4bfb6"/>')
                x += 20.0
            y += 20.0
        parts.append("  <g>" + "".join(dots) + "</g>")

    for s in page.strokes:
        if not s.points:
            continue
        col_hex, alpha = _argb_to_svg_rgba(s.argb_color)
        if s.flags & 1:
            alpha = min(alpha, 0.35)
        d = " ".join(
            f'{"M" if i == 0 else "L"}{px + s.offset_x:.2f} {py + s.offset_y:.2f}'
            for i, (px, py, _) in enumerate(s.points)
        )
        parts.append(
            f'  <path d="{d}" stroke="{col_hex}" stroke-opacity="{alpha:.3f}" '
            f'stroke-width="{s.base_width_pt:.2f}" stroke-linecap="round" stroke-linejoin="round" fill="none"/>'
        )
    for tb in page.text_blocks:
        col_hex, alpha = _argb_to_svg_rgba(tb.argb_color)
        esc = html.escape(tb.text)
        parts.append(
            f'  <text x="{tb.x:.2f}" y="{tb.y + tb.font_size_pt:.2f}" fill="{col_hex}" '
            f'fill-opacity="{alpha:.3f}" font-size="{tb.font_size_pt:.2f}" font-family="sans-serif">{esc}</text>'
        )
    parts.append("</svg>\n")
    return "\n".join(parts)


def pages_to_xopp_bytes(pages: List[InkLeafPage], title: str = "SilexNib Export") -> bytes:
    style_map = {0: "graph", 1: "ruled", 2: "dotted", 3: "plain"}
    lines = [
        '<?xml version="1.0" standalone="no"?>',
        '<xournal creator="SilexNib ilp1_tool" fileversion="4">',
        f"<title>{html.escape(title)}</title>",
    ]
    for pg in pages:
        bg_hex, _ = _argb_to_svg_rgba(pg.bg_argb)
        st = style_map.get(pg.paper_style, "plain")
        lines.append(f'<page width="{pg.page_width_pt:.2f}" height="{pg.page_height_pt:.2f}">')
        lines.append(f'<background type="solid" color="{bg_hex}ff" style="{st}"/>')
        lines.append("<layer>")
        for s in pg.strokes:
            if not s.points:
                continue
            tool = "highlighter" if (s.flags & 1) else "pen"
            col_hex, _ = _argb_to_svg_rgba(s.argb_color)
            alpha_hex = "55" if (s.flags & 1) else f"{(s.argb_color >> 24) & 0xFF:02x}"
            coords = " ".join(f"{px + s.offset_x:.2f} {py + s.offset_y:.2f}" for px, py, _ in s.points)
            lines.append(f'<stroke tool="{tool}" ts="0" fn="" color="{col_hex}{alpha_hex}" width="{s.base_width_pt:.2f}">{coords}</stroke>')
        for tb in pg.text_blocks:
            col_hex, _ = _argb_to_svg_rgba(tb.argb_color)
            lines.append(
                f'<text font="Sans" size="{tb.font_size_pt:.2f}" x="{tb.x:.2f}" y="{tb.y:.2f}" '
                f'color="{col_hex}ff">{html.escape(tb.text)}</text>'
            )
        lines.append("</layer>")
        lines.append("</page>")
    lines.append("</xournal>\n")
    return gzip.compress("\n".join(lines).encode("utf-8"))


def create_snb(bundle_dir: Path, title: str, preset: str = "A5", landscape: bool = False, style: str = "grid") -> None:
    if preset not in PAPER_PRESETS:
        raise ValueError(f"Unsupported preset: {preset!r}")
    if style.lower() not in PAPER_STYLE_NAMES:
        raise ValueError(f"Unsupported style: {style!r}")
    w, h = PAPER_PRESETS[preset]
    if landscape:
        w, h = h, w
    now_ms = int(time.time() * 1000)
    page_id = f"p_{uuid.uuid4().hex[:16]}"
    rel = f"pages/{page_id}.ilp"
    (bundle_dir / "pages").mkdir(parents=True, exist_ok=True)
    page = InkLeafPage(page_width_pt=w, page_height_pt=h, paper_style=PAPER_STYLE_NAMES[style.lower()])
    (bundle_dir / rel).write_bytes(page.to_bytes())
    manifest = {
        "format": "silex-notebook",
        "version": 1,
        "id": str(uuid.uuid4()),
        "title": title,
        "coverColor": "#8C6F52",
        "defaultPreset": preset,
        "defaultLandscape": landscape,
        "defaultPaperStyle": style.lower(),
        "defaultBgArgb": "0xFFFAF8F3",
        "updatedHlcMs": now_ms,
        "pages": [{
            "id": page_id,
            "file": rel,
            "orderKey": "000000",
            "createdHlcMs": now_ms,
            "orderUpdatedHlcMs": now_ms,
        }],
        "deletedPages": [],
    }
    (bundle_dir / "notebook.json").write_text(json.dumps(manifest, indent=2, ensure_ascii=False) + "\n", encoding="utf-8")


def load_snb_manifest(bundle_dir: Path) -> dict:
    mf_path = bundle_dir / "notebook.json"
    if mf_path.is_symlink() or not mf_path.is_file():
        raise ValueError(f"Missing or symlinked notebook.json in {bundle_dir}")
    mf = json.loads(mf_path.read_text(encoding="utf-8"))
    if mf.get("format") != "silex-notebook" or mf.get("version") != 1:
        raise ValueError("Invalid notebook.json format or version")
    pages = mf.get("pages", [])
    if not isinstance(pages, list) or len(pages) > MAX_PAGES:
        raise ValueError("Invalid pages array in notebook.json")
    return mf


def validate_snb(bundle_dir: Path) -> int:
    mf = load_snb_manifest(bundle_dir)
    count = 0
    for p in mf["pages"]:
        rel = p.get("file") or f"pages/{p['id']}.ilp"
        ilp_path = resolve_safe_page_path(bundle_dir, rel)
        if not ilp_path.is_file():
            raise ValueError(f"Missing page file: {rel}")
        InkLeafPage.from_bytes(ilp_path.read_bytes())
        count += 1
    return count


def merge_snb(dir_a: Path, dir_b: Path, out_dir: Path) -> dict:
    ma = load_snb_manifest(dir_a)
    mb = load_snb_manifest(dir_b)
    win = mb if (mb.get("updatedHlcMs", 0), mb.get("title", "")) > (ma.get("updatedHlcMs", 0), ma.get("title", "")) else ma

    del_map: Dict[str, int] = {}
    for d in (*ma.get("deletedPages", []), *mb.get("deletedPages", [])):
        did = d.get("id", "")
        if did:
            del_map[did] = max(del_map.get(did, 0), int(d.get("deletedHlcMs", 0)))

    page_map: Dict[str, dict] = {}
    for src in (ma, mb):
        for p in src.get("pages", []):
            pid = p["id"]
            if pid in del_map and del_map[pid] >= int(p.get("createdHlcMs", 0)):
                continue
            rel = p.get("file") or f"pages/{pid}.ilp"
            if not is_safe_page_rel_file(rel):
                raise ValueError(f"Unsafe page path in manifest: {rel!r}")
            cur = page_map.get(pid)
            if cur is None or (int(p.get("orderUpdatedHlcMs", 0)), p.get("orderKey", "")) > (
                int(cur.get("orderUpdatedHlcMs", 0)), cur.get("orderKey", "")
            ):
                page_map[pid] = {
                    "id": pid,
                    "file": rel,
                    "orderKey": p.get("orderKey", ""),
                    "createdHlcMs": int(p.get("createdHlcMs", 0)),
                    "orderUpdatedHlcMs": int(p.get("orderUpdatedHlcMs", 0)),
                }

    sorted_pages = sorted(page_map.values(), key=lambda p: (p["orderKey"], p["createdHlcMs"], p["id"]))
    (out_dir / "pages").mkdir(parents=True, exist_ok=True)
    for p in sorted_pages:
        rel = p["file"]
        pa = resolve_safe_page_path(dir_a, rel)
        pb = resolve_safe_page_path(dir_b, rel)
        page_a = InkLeafPage.from_bytes(pa.read_bytes()) if pa.is_file() else None
        page_b = InkLeafPage.from_bytes(pb.read_bytes()) if pb.is_file() else None
        if page_a and page_b:
            merged_pg = InkLeafPage.merge(page_a, page_b)
        elif page_a or page_b:
            merged_pg = page_a or page_b
        else:
            continue
        assert merged_pg is not None
        (out_dir / rel).write_bytes(merged_pg.to_bytes())

    merged_mf = {
        "format": "silex-notebook",
        "version": 1,
        "id": win.get("id") or ma.get("id") or mb.get("id") or str(uuid.uuid4()),
        "title": win.get("title", "Notebook"),
        "coverColor": win.get("coverColor", "#8C6F52"),
        "defaultPreset": win.get("defaultPreset", "A5"),
        "defaultLandscape": bool(win.get("defaultLandscape", False)),
        "defaultPaperStyle": win.get("defaultPaperStyle", "grid"),
        "defaultBgArgb": win.get("defaultBgArgb", "0xFFFAF8F3"),
        "updatedHlcMs": int(win.get("updatedHlcMs", 0)),
        "pages": sorted_pages,
        "deletedPages": [{"id": k, "deletedHlcMs": del_map[k]} for k in sorted(del_map.keys())],
    }
    (out_dir / "notebook.json").write_text(json.dumps(merged_mf, indent=2, ensure_ascii=False) + "\n", encoding="utf-8")
    return merged_mf


def inspect_target(path: Path) -> None:
    if path.is_dir() and (path / "notebook.json").is_file():
        manifest = load_snb_manifest(path)
        print(f"Notebook: {manifest.get('title', path.stem)} (v{manifest.get('version', 1)})")
        pages = manifest.get("pages", [])
        print(f"Pages: {len(pages)}, Deleted: {len(manifest.get('deletedPages', []))}, Landscape: {bool(manifest.get('defaultLandscape', False))}")
        for idx, p in enumerate(pages, 1):
            rel = p.get("file") or f"pages/{p['id']}.ilp"
            ilp = resolve_safe_page_path(path, rel)
            if ilp.is_file():
                page = InkLeafPage.from_bytes(ilp.read_bytes())
                style = PAPER_STYLES.get(page.paper_style, str(page.paper_style))
                print(
                    f"  [{idx}] {rel}: {page.page_width_pt:.0f}x{page.page_height_pt:.0f}pt {style} "
                    f"bg=0x{page.bg_argb:08X} strokes={len(page.strokes)} texts={len(page.text_blocks)} tombstones={len(page.tombstones)}"
                )
        return

    page = InkLeafPage.from_bytes(path.read_bytes())
    style = PAPER_STYLES.get(page.paper_style, str(page.paper_style))
    print(
        f"ILP1 {path.name}: {page.page_width_pt:.0f}x{page.page_height_pt:.0f}pt {style} "
        f"bg=0x{page.bg_argb:08X} strokes={len(page.strokes)} texts={len(page.text_blocks)} tombstones={len(page.tombstones)}"
    )


def _load_pages_from_target(src: Path) -> Tuple[str, List[InkLeafPage]]:
    if src.is_dir() and (src / "notebook.json").is_file():
        mf = load_snb_manifest(src)
        pages = []
        for p in mf["pages"]:
            rel = p.get("file") or f"pages/{p['id']}.ilp"
            ilp = resolve_safe_page_path(src, rel)
            if ilp.is_file():
                pages.append(InkLeafPage.from_bytes(ilp.read_bytes()))
        return str(mf.get("title", src.stem)), pages
    return src.stem, [InkLeafPage.from_bytes(src.read_bytes())]


def _self_test() -> None:
    sample = InkLeafPage(
        strokes=[InkStroke(1, 2, 1795675200000, 0xFF1E293B, 2.2, 0, 0.0, 0.0, 0, [(10.0, 20.0, 0.7), (80.0, 45.0, 0.8)])],
        text_blocks=[InkTextBlock(3, 4, 1795675200001, 24.0, 60.0, 200.0, 15.0, 0xFF262420, "Hello SilexNib!")],
        tombstones=[InkTombstone(9, 10, 1795675200002)],
    )
    decoded = InkLeafPage.from_bytes(sample.to_bytes())
    assert decoded.strokes[0].points[1][0] == 80.0
    assert decoded.text_blocks[0].text == "Hello SilexNib!"
    assert decoded.tombstones[0].target_id_low == 10

    # Reject NaN page width & path traversal
    bad = bytearray(sample.to_bytes())
    bad[8:12] = struct.pack("<f", float("nan"))
    try:
        InkLeafPage.from_bytes(bytes(bad))
        raise AssertionError("NaN page width should fail")
    except ValueError:
        pass
    assert is_safe_page_rel_file("pages/p_01.ilp")
    assert not is_safe_page_rel_file("../secret.ilp")
    assert not is_safe_page_rel_file("pages/../secret.ilp")

    with tempfile.TemporaryDirectory() as td:
        tmp = Path(td)
        nb_a = tmp / "a.snb"
        nb_b = tmp / "b.snb"
        nb_out = tmp / "merged.snb"
        create_snb(nb_a, "Demo A", preset="A5", landscape=False, style="grid")
        create_snb(nb_b, "Demo B", preset="A4", landscape=True, style="dotted")
        assert validate_snb(nb_a) == 1
        assert validate_snb(nb_b) == 1

        # Add a stroke to page 1 of nb_a and merge with nb_b
        mf_a = load_snb_manifest(nb_a)
        p1_path = resolve_safe_page_path(nb_a, mf_a["pages"][0]["file"])
        p1_path.write_bytes(sample.to_bytes())
        merged_mf = merge_snb(nb_a, nb_b, nb_out)
        assert len(merged_mf["pages"]) == 2
        assert validate_snb(nb_out) == 2

        svg = page_to_svg(sample)
        assert "<svg " in svg and "Hello SilexNib!" in svg
        xopp = pages_to_xopp_bytes([sample], "Test")
        xml = gzip.decompress(xopp).decode("utf-8")
        assert "<xournal " in xml and "Hello SilexNib!" in xml

    print("[PASS] ILP1 & .snb codec, security, CRDT merge, SVG & XOPP self-tests succeeded.")


def main(argv: List[str]) -> int:
    if len(argv) < 2 or argv[1] == "--self-test":
        _self_test()
        return 0
    cmd = argv[1]
    if cmd == "inspect" and len(argv) == 3:
        inspect_target(Path(argv[2]))
    elif cmd == "snb-create" and len(argv) >= 3:
        out = Path(argv[2])
        title = out.stem
        preset = "A5"
        landscape = False
        style = "grid"
        i = 3
        while i < len(argv):
            if argv[i] == "--title" and i + 1 < len(argv):
                title = argv[i + 1]; i += 2
            elif argv[i] == "--preset" and i + 1 < len(argv):
                preset = argv[i + 1]; i += 2
            elif argv[i] == "--style" and i + 1 < len(argv):
                style = argv[i + 1]; i += 2
            elif argv[i] == "--landscape":
                landscape = True; i += 1
            else:
                raise SystemExit(f"Unknown option: {argv[i]}")
        create_snb(out, title=title, preset=preset, landscape=landscape, style=style)
        print(f"Created {out}")
    elif cmd == "snb-validate" and len(argv) == 3:
        cnt = validate_snb(Path(argv[2]))
        print(f"OK ({cnt} page(s) validated)")
    elif cmd == "snb-merge" and len(argv) == 5:
        mf = merge_snb(Path(argv[2]), Path(argv[3]), Path(argv[4]))
        print(f"Merged -> {argv[4]} ({len(mf['pages'])} pages)")
    elif cmd == "snb-export-svg" and len(argv) == 4:
        _, pages = _load_pages_from_target(Path(argv[2]))
        out = Path(argv[3])
        if len(pages) == 1 and out.suffix.lower() == ".svg":
            out.write_text(page_to_svg(pages[0]), encoding="utf-8")
        else:
            out.mkdir(parents=True, exist_ok=True)
            for idx, pg in enumerate(pages, 1):
                (out / f"page_{idx:03d}.svg").write_text(page_to_svg(pg), encoding="utf-8")
        print(f"Exported {len(pages)} SVG page(s) to {out}")
    elif cmd == "snb-export-xopp" and len(argv) == 4:
        title, pages = _load_pages_from_target(Path(argv[2]))
        Path(argv[3]).write_bytes(pages_to_xopp_bytes(pages, title=title))
        print(f"Exported {len(pages)} page(s) to {argv[3]}")
    elif len(argv) == 2 and not cmd.startswith("-"):
        inspect_target(Path(cmd))
    else:
        print(
            "Usage:\n"
            "  ilp1_tool.py --self-test\n"
            "  ilp1_tool.py [inspect] <file.ilp|notebook.snb>\n"
            "  ilp1_tool.py snb-create <out.snb> [--title T] [--preset A5|B5|A4|iPad3x4] [--landscape] [--style grid|ruled|dotted|blank]\n"
            "  ilp1_tool.py snb-validate <notebook.snb>\n"
            "  ilp1_tool.py snb-merge <a.snb> <b.snb> <out.snb>\n"
            "  ilp1_tool.py snb-export-svg <notebook.snb|page.ilp> <out.svg|out_dir>\n"
            "  ilp1_tool.py snb-export-xopp <notebook.snb|page.ilp> <out.xopp>",
            file=sys.stderr,
        )
        return 2
    return 0


if __name__ == "__main__":
    raise SystemExit(main(sys.argv))
