# Silex Open Handwriting Format Specification (`ILP1`, `LAYR` & `*.snb/`)

**Status**: Stable v1.2 (2026-12-27)  
**License**: [CC0 1.0 Universal (Public Domain)](../LICENSE-SPEC) — **third-party note-taking, handwriting, drawing, and sync apps are warmly welcome to read, write, convert, and interoperate with `ILP1`, `LAYR`, and `*.snb/` with zero licensing restrictions.**

---

## 1. Design Philosophy

1. **Physical Page-by-Page Notebooks & Drawing Canvases (Not an Infinite Canvas)**  
   Every page has an explicit physical paper or drawing canvas size (`A5`, `B5`, `A4`, `iPad3x4`, `Square1x1`, `Canvas4x3`, `Canvas16x9`, or custom `widthPt × heightPt`), paper ruling (`Grid`, `Ruled`, `Dotted`, `Blank`), and optional ordered vector layers (`LAYR`), matching real notebooks and storyboards while printing cleanly to vector PDF.
2. **Small Per-Page Files for Fast, Conflict-Free Sync**  
   A notebook is a plain directory (`MyNotebook.snb/`). Each page is a compact standalone `*.ilp` binary file (typically `15–50 KB`). Editing page 18 only writes and syncs page 18 — never rewriting the whole notebook. Cross-page edits never conflict, and concurrent edits to the same page merge deterministically via `ILP1` + `LAYR` CRDT rules.
3. **Zero Vendor Lock-In & Companion Markdown Sketches**  
   No proprietary encryption, no opaque platform-locked blobs (such as Apple `PKDrawing`), deterministic Hybrid Logical Clock (HLC) + Tombstone CRDT merging, optional sibling companion notebooks (`<note_stem>.snb/` alongside `<note_stem>.md` with zero Markdown syntax extensions), plus four standard exports: **multi-page vector PDF (`.pdf`)**, **high-resolution PNG (`.png`)**, **layered vector SVG (`.svg`)**, and **Xournal++ (`.xopp`)**.

---

## 2. Multi-Page Notebook Container: `*.snb/`

On disk, a notebook is a regular folder ending with `.snb`:

```text
2026_Planner.snb/
├── notebook.json              # Human-readable UTF-8 JSON manifest & page order
└── pages/
    ├── p_019ab3f0a1.ilp       # Page 1 (ILP1 little-endian binary + optional LAYR chunk)
    ├── p_019ab3f0b2.ilp       # Page 2
    └── ...
```

Standalone single-page `*.ilp` files (for quick sketches or images embedded inside a note's `./<note_stem>.assets/` directory) are also first-class.

### 2.1 Companion Note Sketch Convention (`<note_stem>.snb/`)

A Markdown note `<dir>/<stem>.md` may have an optional read/write handwritten companion notebook at `<dir>/<stem>.snb/` in the same directory. Third-party Markdown editors need zero custom syntax to preserve or rename it alongside the note.

### 2.2 `notebook.json` Schema (v1.2)

Formal JSON Schema: [`notebook.schema.json`](./notebook.schema.json)

```json
{
  "format": "silex-notebook",
  "version": 1,
  "id": "019ab3f0-7c21-7a4b-9e10-8a1f3c9d0001",
  "title": "2026 Planner",
  "coverColor": "#8C6F52",
  "defaultPreset": "A5",
  "defaultLandscape": false,
  "defaultPaperStyle": "grid",
  "defaultBgArgb": "0xFFFAF8F3",
  "updatedHlcMs": 1795675200000,
  "pages": [
    {
      "id": "p_019ab3f0a1",
      "file": "pages/p_019ab3f0a1.ilp",
      "orderKey": "000000",
      "createdHlcMs": 1795675200000,
      "orderUpdatedHlcMs": 1795675200000
    }
  ],
  "deletedPages": [
    {
      "id": "p_019ab3e900",
      "deletedHlcMs": 1795675100000
    }
  ]
}
```

**Security path requirement**: Every `pages[i].file` MUST match `pages/<single-segment>.ilp` with no `..`, `/`, `\`, control characters, or symlinks. Parsers MUST reject any manifest entry escaping `<notebook>.snb/pages/`.

### 2.3 Standard Paper & Drawing Canvas Presets (PDF Points, `72 pt = 1 inch`)

| Preset | Default `W × H` (pt) | Physical Size / Ratio | Typical Use |
| --- | --- | --- | --- |
| `A5` (default) | `420.0 × 595.0` | `148 × 210 mm` | Everyday planner, fits iPad mini portrait |
| `B5` | `499.0 × 709.0` | `176 × 250 mm` | Study notebook / engineering pad |
| `A4` | `595.0 × 842.0` | `210 × 297 mm` | Standard printable document / sheet |
| `iPad3x4` | `768.0 × 1024.0` | `3:4` full-screen ratio | Full-screen iPad sketch page |
| `Square1x1` | `768.0 × 768.0` | `1:1` square | Icons, avatars, square illustrations & card sketches |
| `Canvas4x3` | `1024.0 × 768.0` | `4:3` landscape canvas | Storyboards, whiteboards, illustrations & layouts |
| `Canvas16x9` | `1280.0 × 720.0` | `16:9` widescreen canvas | Presentation sketches, system diagrams & widescreen storyboards |

- Portrait presets (`A5`, `B5`, `A4`, `iPad3x4`) swap `W × H` when `defaultLandscape` is `true`.
- `Square1x1` is always `768.0 × 768.0` regardless of `defaultLandscape`.
- Landscape-by-default Gallery presets (`Canvas4x3`, `Canvas16x9`) default to `1024.0 × 768.0` / `1280.0 × 720.0` when `defaultLandscape` is `false` and rotate to `768.0 × 1024.0` / `720.0 × 1280.0` when rotated (`defaultLandscape` is `true`).
- Mixed page sizes, aspect ratios, and orientations inside the same `.snb/` bundle are valid because every `.ilp` page stores its own exact `pageWidthPt` and `pageHeightPt`.

### 2.4 Deterministic `notebook.json` Merge Algorithm

When two devices concurrently edit `notebook.json`:
1. Select notebook-level metadata (`title`, `coverColor`, `defaultPreset`, `defaultLandscape`, `defaultPaperStyle`, `defaultBgArgb`) from the side with the higher `updatedHlcMs`, breaking exact timestamp ties deterministically by the tuple `(title, coverColor, defaultPreset, defaultLandscape, defaultPaperStyle, defaultBgArgb)`.
2. Take the union of `deletedPages` keyed by `id`, keeping the highest `deletedHlcMs`.
3. Take the union of `pages` keyed by `id`, excluding entries present in `deletedPages` where `deletedHlcMs >= createdHlcMs`. For matching `id`s, keep the record with the higher `orderUpdatedHlcMs` (breaking exact ties deterministically by `(orderKey, createdHlcMs, file)`).
4. Sort surviving pages deterministically by `(orderKey, createdHlcMs, id)` and scan `pages/*.ilp` to recover any unreferenced orphan pages.
5. Write atomically via a unique `*.tmp` temporary file (`O_EXCL | O_NOFOLLOW`, `write -> fsync -> rename`).

---

## 3. Single-Page Binary Format: `ILP1` (`*.ilp`) + Optional `LAYR` Chunk

All multi-byte fields are **Little-Endian** (`<`) with IEEE-754 32-bit floats (`float32`).

### 3.1 File Header (`40 Bytes`)

| Offset | Size | Type | Field | Notes |
| --- | --- | --- | --- | --- |
| `0` | 4 B | ASCII | `magic` | Exact bytes `"ILP1"` (`49 4C 50 31`) |
| `4` | 4 B | `uint32` | `version` | `1` |
| `8` | 4 B | `float32` | `pageWidthPt` | Finite width in PDF points (`[32.0, 8192.0]`) |
| `12` | 4 B | `float32` | `pageHeightPt` | Finite height in PDF points (`[32.0, 8192.0]`) |
| `16` | 4 B | `uint32` | `paperStyle` | `0 = Grid`, `1 = Ruled`, `2 = Dotted`, `3 = Blank` |
| `20` | 4 B | `uint32` | `bgArgb` | Background color `0xAARRGGBB` (e.g. `0xFFFAF8F3` warm paper, `0xFFFFFFFF` white) |
| `24` | 4 B | `uint32` | `strokeCount` | Number of `Stroke` records (`<= 500,000`) |
| `28` | 4 B | `uint32` | `textBlockCount` | Number of `TextBlock` records (`<= 100,000`) |
| `32` | 4 B | `uint32` | `tombstoneCount` | Number of `Tombstone` records (`<= 500,000`) |
| `36` | 4 B | `uint32` | `reserved` | `0` (must be ignored on read by v1 parsers) |

### 3.2 `Stroke` Record (repeated `strokeCount` times)

| Type | Field | Notes |
| --- | --- | --- |
| `uint64` | `idHigh` | High 64 bits of 128-bit unique stroke ID |
| `uint64` | `idLow` | Low 64 bits of 128-bit unique stroke ID |
| `uint64` | `createdHlcMs` | Creation HLC timestamp in milliseconds (defines deterministic z-order within a layer) |
| `uint32` | `argbColor` | `0xAARRGGBB` ink color |
| `float32` | `baseWidthPt` | Finite base width in PDF points (clamped to `[0.1, 200.0]`) |
| `uint32` | `flags` | Bitfield: `bit 0` (`0x01`) = Highlighter (`0` = Pen); `bits 1..3` (`(flags >> 1) & 0x7`) = brush variant (`0 = Fountain`, `1 = Ballpoint`, `2 = Brush`, `3 = Pencil`) |
| `float32` | `offsetX` | Finite translation offset X in pt (`[-100000, 100000]`, default `0.0`) |
| `float32` | `offsetY` | Finite translation offset Y in pt (`[-100000, 100000]`, default `0.0`) |
| `uint64` | `offsetUpdatedHlcMs` | LWW HLC timestamp for `offsetX` / `offsetY` / `argbColor` / `baseWidthPt` / `flags` / layer-rebind / `points` updates |
| `uint32` | `pointCount` | Number of points (`<= 500,000`; total points across page `<= 2,000,000`) |
| `Point[pointCount]` | `points` | Each point is 12 bytes: finite `float32 x`, `float32 y` (`[-100000, 100000]`), `float32 pressure` (clamped `[0.0, 2.0]`) |

Final rendered coordinates for a point are `(point.x + offsetX, point.y + offsetY)`. Without a trailing `LAYR` binding, every stroke belongs to the implicit default bottom layer `(0, 0)`.

### 3.3 `TextBlock` Record (repeated `textBlockCount` times)

| Type | Field | Notes |
| --- | --- | --- |
| `uint64` | `idHigh` | High 64 bits of 128-bit unique text block ID |
| `uint64` | `idLow` | Low 64 bits of 128-bit unique text block ID |
| `uint64` | `updatedHlcMs` | Last-Write-Wins HLC timestamp in milliseconds |
| `float32` | `x` | Finite top-left X in pt (`[-100000, 100000]`) |
| `float32` | `y` | Finite top-left Y in pt (`[-100000, 100000]`) |
| `float32` | `width` | Finite wrapping box width in pt (clamped `[16.0, 16384.0]`) |
| `float32` | `fontSizePt` | Finite font size in pt (clamped `[4.0, 512.0]`, default `15.0`) |
| `uint32` | `argbColor` | Text color `0xAARRGGBB` |
| `uint32` | `utf8Len` | UTF-8 byte length (`<= 4 MiB`; total text across page `<= 16 MiB`) |
| `uint8[utf8Len]` | `text` | Unterminated UTF-8 string (indexed for full-text vault search) |

### 3.4 `Tombstone` Record (repeated `tombstoneCount` times, `24 Bytes` each)

| Type | Field | Notes |
| --- | --- | --- |
| `uint64` | `targetIdHigh` | High 64 bits of deleted stroke or text block ID |
| `uint64` | `targetIdLow` | Low 64 bits of deleted stroke or text block ID |
| `uint64` | `deletedHlcMs` | Deletion HLC timestamp in milliseconds |

### 3.5 Optional Trailing Vector Layer Chunk: `LAYR` (Zero-Overhead Backward Compatible)

Per-page ordered vector layers are stored in an optional trailing `"LAYR"` chunk appended immediately after the `ILP1` `Tombstones` section:

- **Zero-overhead single-layer compatibility**: When a page only uses the default implicit single layer (`layerTombstones` is empty, no stroke has a non-zero `(layerIdHigh, layerIdLow)`, and `layers` is either empty or contains a single layer with `id = (0, 0)`, `visible = true`, `locked = false`, `blendMode = 0 (Normal)`, `|opacity - 1.0| <= 0.001`, and `name` empty or `"Layer 1"`), encoders MUST **omit the `LAYR` chunk entirely** so single-layer `.ilp` files stay byte-for-byte identical to legacy `ILP1`.
- **Backward & forward compatibility**: Legacy `ILP1` readers stop after `Tombstones` and still render every stroke cleanly. Readers supporting `LAYR` inspect remaining bytes after `Tombstones`:
  - `0` remaining bytes: valid legacy single-layer page (`layerCount = 0`, implicit Layer 1 `(0, 0)`).
  - Remaining bytes do NOT match a prefix of `"LAYR"`: ignore unknown future trailing chunk and succeed.
  - Remaining bytes match a prefix of `"LAYR"` (`"L"`, `"LA"`, `"LAY"`, `"LAYR"`): the chunk MUST decode cleanly without truncation or bound violation; otherwise decoding fails atomically.

#### `LAYR` Chunk Header (`20 Bytes`)

| Offset | Size | Type | Field | Notes |
| --- | --- | --- | --- | --- |
| `0` | 4 B | ASCII | `magic` | Exact bytes `"LAYR"` (`4C 41 59 52`) |
| `4` | 4 B | `uint32` | `version` | `1` |
| `8` | 4 B | `uint32` | `layerCount` | Number of `Layer` records (`<= 512`), stored bottom-to-top |
| `12` | 4 B | `uint32` | `layerTombstoneCount` | Number of `LayerTombstone` records (`<= 4,096`) |
| `16` | 4 B | `uint32` | `strokeBindingCount` | Number of `StrokeLayerBinding` records (`<= strokeCount`; strokes on default layer `(0, 0)` are omitted) |

#### `Layer` Record (repeated `layerCount` times)

| Type | Field | Notes |
| --- | --- | --- |
| `uint64` | `idHigh` | High 64 bits of 128-bit layer ID (`(0, 0)` reserved for implicit default bottom layer) |
| `uint64` | `idLow` | Low 64 bits of 128-bit layer ID |
| `float32` | `opacity` | Layer opacity in `[0.0, 1.0]` (non-finite normalizes to `1.0`, out-of-range clamped) |
| `uint32` | `flags` | Bitfield: `bit 0` (`0x01`) = `visible`; `bit 1` (`0x02`) = `locked`; `bits 4..7` (`(flags >> 4) & 0xF`) = `blendMode` (`0 = Normal`, `1 = Multiply`; unknown values fall back to `0 = Normal`) |
| `uint64` | `createdHlcMs` | Creation HLC timestamp in milliseconds |
| `uint64` | `propsUpdatedHlcMs` | LWW HLC timestamp for `name`, `opacity`, `visible`, `locked`, `blendMode` |
| `uint64` | `orderUpdatedHlcMs` | LWW HLC timestamp for `orderKey` |
| `uint32` | `nameLen` | UTF-8 byte length of layer name (`<= 256`) |
| `uint8[nameLen]` | `name` | Unterminated UTF-8 layer name |
| `uint32` | `orderKeyLen` | Byte length of sort key (`<= 256`) |
| `uint8[orderKeyLen]` | `orderKey` | UTF-8 lexicographic bottom-to-top ordering key (e.g. `"000000"`, `"000100"`) |

#### `LayerTombstone` Record (repeated `layerTombstoneCount` times, `24 Bytes` each)

| Type | Field | Notes |
| --- | --- | --- |
| `uint64` | `targetIdHigh` | High 64 bits of deleted layer ID |
| `uint64` | `targetIdLow` | Low 64 bits of deleted layer ID |
| `uint64` | `deletedHlcMs` | Deletion HLC timestamp in milliseconds |

#### `StrokeLayerBinding` Record (repeated `strokeBindingCount` times, `20 Bytes` each)

| Type | Field | Notes |
| --- | --- | --- |
| `uint32` | `strokeIndex` | 0-based index into the page's `strokes[]` array (MUST be `< strokeCount`) |
| `uint64` | `layerIdHigh` | High 64 bits of target layer ID |
| `uint64` | `layerIdLow` | Low 64 bits of target layer ID |

#### Layer Compositing Semantics

Renderers composite visible layers strictly bottom-to-top (`layers[0]` to `layers[layerCount - 1]`), skipping layers with `visible == false`. `Multiply` (`blendMode == 1`) uses standard W3C / Porter-Duff straight-alpha multiply compositing: `out = dst * (1 - a) + (src * dst) * a` (exported to SVG as `style="mix-blend-mode:multiply"`).

### 3.6 Lossless Concurrent Page Merge (`ILP1` + `LAYR` CRDT / Set-Union)

When merging local page `A` and remote page `B` (for example after concurrent offline edits on two devices):
1. **Tombstones**: Union by `(targetIdHigh, targetIdLow)`, keeping `max(deletedHlcMs)`.
2. **Strokes**: Union by `(idHigh, idLow)`, removing any stroke present in `Tombstones`. For identical IDs, keep the record with the larger `offsetUpdatedHlcMs`; on exact timestamp tie, break ties deterministically by `(offsetX, offsetY, baseWidthPt, argbColor, pointCount, layerIdHigh, layerIdLow, flags, createdHlcMs, points)` so `merge(A, B) == merge(B, A)` byte-for-byte (copying all fields including `flags` and layer ID). Sort deterministically by `(createdHlcMs, idHigh, idLow)`.
3. **TextBlocks**: Union by `(idHigh, idLow)`, removing any block with a tombstone where `deletedHlcMs >= updatedHlcMs` (so `deletedHlcMs < updatedHlcMs` resurrects cleanly). For identical IDs, keep the record with the larger `updatedHlcMs` (breaking ties deterministically by `(utf8Len, textBytes, argbColor, x, y, width, fontSizePt)`).
4. **Vector Layers (`LAYR`)**:
   - If neither `A` nor `B` has non-default layers, the merged page keeps `0` explicit layers and `0` layer tombstones (omitting `LAYR`).
   - Otherwise, union `layerTombstones` by `(targetIdHigh, targetIdLow)` keeping `max(deletedHlcMs)`.
   - Take the union of effective layers from `A` and `B` (treating `layerCount == 0` as the implicit default layer `(0, 0)`, name `"Layer 1"`, `orderKey = "000000"`), excluding any layer with a tombstone where `deletedHlcMs >= createdHlcMs` (except `(0, 0)` when `deletedHlcMs == 0`).
   - For identical `(idHigh, idLow)`: if `createdHlcMs` differs, keep the record with the higher `createdHlcMs`; when equal, merge properties (`name`, `opacity`, `visible`, `locked`, `blendMode`) independently by higher `propsUpdatedHlcMs` (tie-break `(name, opacity, visible, locked, blendMode)`) and merge `orderKey` independently by higher `orderUpdatedHlcMs` (tie-break `orderKey`).
   - Rescue any layer ID still referenced by a surviving stroke in deterministic stroke order, ensure at least 1 layer remains, and sort deterministically by `(orderKey, createdHlcMs, idHigh, idLow)`.
5. **Atomic Write**: Write merged binary to unique `*.tmp`, `fsync`, and atomically `rename` into place.

---

## 4. Interoperability Exports (`.pdf`, `.png`, `.svg` & `.xopp`)

- **Vector PDF (`.pdf`)**: Exact per-page dimensions (`pageWidthPt × pageHeightPt`), bottom-to-top visible layer compositing (including layer opacity and `Multiply`), vector ruling lines, variable-width pen strokes, translucent multiply highlighters, and selectable/searchable UTF-8 text layers for `TextBlocks`.
- **High-Resolution PNG (`.png`)**: Crisp rasterized page output compositing paper background and all visible vector layers with `Multiply` blending.
- **Layered Vector SVG (`.svg`)**: Standard `<svg viewBox="0 0 W H">` preserving each visible layer as its own `<g>` group with opacity and `mix-blend-mode:multiply` (skipping hidden layers), plus standalone conversion via `ilp1_tool.py snb-export-svg`.
- **Xournal++ (`.xopp`)**: Standard gzip-compressed XML (`fileversion="4"`), mapping `*.snb/` pages to `<page>`, `paperStyle` + `bgArgb` to `<background style="graph|ruled|dotted|plain"/>`, strokes (with `offsetX`/`offsetY` applied) to `<stroke tool="pen|highlighter"/>`, and text blocks to `<text>`.

---

## 5. Reference Implementations (CC0 1.0 Public Domain)

All reference libraries and CLI tools under `spec/` are zero-dependency and dedicated to the Public Domain ([CC0 1.0](../LICENSE-SPEC)):

- **Single-header pure C99 `ILP1` + `LAYR` page codec & CRDT merger**: [`ilp1.h`](./ilp1.h) (tests: [`ilp1_test.c`](./ilp1_test.c))
- **Single-header pure C99 `*.snb/` manifest codec, paper presets, path validator & CRDT merger**: [`snb.h`](./snb.h) (tests: [`snb_test.c`](./snb_test.c))
- **Pure C99 verification runner (`-std=c99 -Wall -Wextra -Werror -pedantic`)**: [`run_tests.sh`](./run_tests.sh)
- **Formal `notebook.json` JSON Schema (Draft 2020-12)**: [`notebook.schema.json`](./notebook.schema.json)
- **Zero-dependency Python 3 CLI & library**: [`ilp1_tool.py`](./ilp1_tool.py) (`inspect`, `snb-create`, `snb-validate`, `snb-merge`, `snb-export-svg`, `snb-export-xopp`, `--self-test`)

```c
#define ILP1_IMPLEMENTATION
#include "ilp1.h"
#define SNB_IMPLEMENTATION
#include "snb.h"

/* Merge two concurrent notebook.json manifests deterministically */
snb_manifest ma, mb, mm;
if (snb_manifest_parse_json(json_a, len_a, &ma) == SNB_OK &&
    snb_manifest_parse_json(json_b, len_b, &mb) == SNB_OK &&
    snb_manifest_merge(&ma, &mb, &mm) == SNB_OK) {
    char *out_json = NULL;
    size_t out_len = 0;
    snb_manifest_to_json(&mm, &out_json, &out_len);
    snb_free(out_json);
    snb_manifest_free(&mm);
}
snb_manifest_free(&ma);
snb_manifest_free(&mb);
```
