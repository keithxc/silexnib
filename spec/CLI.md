# Silex CLI Read-Only Terminal Viewer (`silex -cli`)

`silex -cli` is a pure-native, strictly **read-only** terminal workbench built into the `silex` binary for browsing Markdown notes, Daily Notes, code files, EPUB/PDF books, images, and handwritten notebooks (`*.snb/` + `*.ilp`) locally or over headless SSH — with zero X11/Wayland/AppKit window-server requirement and zero disk writes to your vault.

> **Tip:** You can open an interactive, chapter-collapsible copy of this manual inside the terminal at any time via `silex -cli --manual`, by pressing **`F1`** or **`M`**, or from the **`?`** Settings overlay.

---

## 1. Quick Start & Command-Line Flags

```bash
# Open your last-used desktop vault (or Nix-managed vault)
silex -cli

# Open a specific vault directory or preview a single file/notebook
silex -cli ~/my-vault
silex -cli ~/my-vault/Notebook.snb
silex -cli /path/to/external-spec.pdf

# Open the built-in Demo Vault or built-in Manual directly
silex -cli --demo
silex -cli --manual
```

### All CLI Options

| Flag | Description |
| :--- | :--- |
| `-cli`, `--cli` | Launch read-only terminal viewer mode (intercepted before `QApplication`; runs on headless `QCoreApplication`). |
| `--manual` | Open the built-in read-only Operation Manual immediately with `##` chapters auto-folded. |
| `--demo` | Open the built-in Demo Vault. |
| `--dark` / `--light` | Force dark or light terminal color palette (overrides desktop preference for this session). |
| `--graphics <mode>` | Force a specific pixel graphics backend (alias: `--pixel <mode>`). See Section 2 for all 7 modes. |
| `--mono` | Shorthand for `--graphics mono` (strict 1-bit monochrome Braille dots). |
| `--no-mouse` | Disable SGR mouse capture so your terminal handles native mouse text selection directly. |
| `--no-probe` | Skip startup in-band TTY capability probing (`XTVERSION` / Kitty APC / `CSI 16 t` / `DA1`). |
| `--lang <code>` | Session UI language: `en`, `zh-TW`, `ja`, `ko`, `de`. |
| `--dump [COLSxROWS]` | Render a single deterministic plain-UTF-8 frame (default `110x34`) to stdout and exit. |
| `-h`, `--help` | Print CLI usage summary and exit. |
| `-v`, `--version` | Print Silex CLI version and exit. |

---

## 2. SSH Terminal Probing & Two-Layer Graphics Engine

When launched interactively (unless `--no-probe` is set), `silex -cli` sends one compact in-band TTY probe burst (`XTVERSION`, Kitty Graphics `a=q`, `CSI 16 t` cell pixel size, and `DA1` sentinel). Because these queries travel inside the TTY byte stream, **they work transparently across `ssh`** in a single network RTT (typically 1–15 ms on LAN/Tailscale, capped at 90 ms) and automatically detect your local terminal emulator even when `$TERM_PROGRAM` is stripped.

Inside `tmux` or GNU `screen`, Silex detects the multiplexer and safely stays on pure-UTF-8 modes so escape sequences never corrupt your panes.

### Graphics Modes (`--graphics <mode>` or press `m` live)

| Mode | Resolution / Cell | Best For | Compatibility |
| :--- | :---: | :--- | :--- |
| `auto` *(default)* | Adaptive | Probed Kitty -> `kitty`; else Photos/Covers -> `sextant`/`quad`, Handwriting/PDF -> `braille` | 100% safe everywhere |
| `kitty` (`native`) | **True Pixels** (PNG APC) | Full-resolution photos, Apple Pencil ink, PDF pages, EPUB covers (Layer 2) | Ghostty, Kitty, WezTerm |
| `sextant` (`2x3`) | `2×3` + `▀` hybrid, 2-color | Gapless solid-color photos, covers, multi-color sketches (Layer 1) | Ghostty, Kitty, WezTerm, Foot, Konsole, Alacritty |
| `quad` (`2x2`) | `2×2` optimal, 2-color | Gapless solid-color photos & covers on any font (Layer 1) | ~100% universal (incl. macOS `Terminal.app` & `tmux`) |
| `half` (`1x2`) | `1×2` TrueColor `▀` | Classic Carbonyl-style block preview (Layer 1) | ~100% universal |
| `braille` (`2x4`) | `2×4` shaded dots | Fine handwritten strokes & scanned PDFs (highest pure-UTF-8 density) | ~100% universal |
| `mono` (`1-bit`) | `2×4` 1-bit dots | Monochrome / low-color SSH terminals | 100% universal |

### Layer 2 (Kitty Graphics) Lifecycle Guarantees

- **Zero redundant SSH uploads:** Uses an 8-slot terminal-side PNG LRU cache; scrolling tall Fit-Width pages only transmits a ~40-byte placement crop (`a=p`).
- **Flicker-free compositing:** Text diffs and Kitty placements are framed inside `DEC 2026` Synchronized Output.
- **Zero modal overlap:** Opening any overlay (`p`, `f`, `/`, `D`, `V`, `S`, `?`) immediately clears active Kitty placements (`a=d,d=a`) and restores them when the overlay closes.

---

## 3. Supported File Formats

- **Markdown (`.md`)**: Headings with collapsible sections, tables (Unicode box drawing), syntax-highlighted fenced code blocks, task lists, blockquotes, `[[wikilinks]]` + `#heading`/`#page=N` navigation, inline `.assets/` image/sketch previews, and sibling `<stem>.snb` companion sketches (`<`/`>` to flip pages, `o` to open full-screen).
- **Daily Notes**: Hardcoded `00_journal/YYYY/YYYY-MM-DD.md` layout. Opening an unwritten date (`d` or `D` calendar) expands `00_journal/template.md` strictly in memory as a read-only draft preview.
- **Handwritten Notebooks (`*.snb/`) & Quick Sketches (`*.ilp`)**: Loaded strictly with `readOnly = true` (zero disk mutations or sync merges). Rasterized via `libsilex_core`'s pure C++20 software renderer with Fit-to-Width (`0`), Auto-Crop (`a`), Zoom (`+`/`-`), Pan (`h/j/k/l`), and Text Block readout.
- **PDF (`.pdf`)**: Dual mode (`v` toggles **Text + Annotations** vs **Pixel Page** via `PDFium` on Linux / `PDFKit` on macOS), with scanned-paper noise filtering and TOC outline support.
- **EPUB 2/3 & Books Library (`b`)**: Browse vault EPUBs and PDFs in a 3-column GUI shelf with a **Folder directory picker** (`←`/`→` or click folder), format filter (`a`), sort (`s`), live cover preview, clickable `[Open]` & `[☰ Outline]`, dedicated **Book TOC popup (`t` / `Enter`)**, inline images, and full-book search.
- **Code & Plain Text (38+ languages)**: Native C++20 syntax highlighting, line-number gutter, and soft-wrap toggle (`w`).
- **Images & Binary Files**: Pure-CPU raster decoding (`PNG/JPEG/WebP/GIF/BMP/TIFF`; SVG explicitly skipped in headless mode to guarantee zero GUI font dependency) and safe metadata display for binary files.

---

## 4. Markdown Heading Folding

Heading folding works in both the built-in Manual (where `##` sections start collapsed automatically) and any Markdown note in your vault:

- **`z`**: Toggle fold on the focused heading (or the heading enclosing the top of the viewport).
- **`Z`** (Shift+Z): Toggle **Fold All / Unfold All** across the document. On single-`#` documents, `Z` folds all `##` chapters while keeping the `#` title visible.
- **`J` / `K`** (Shift+J / Shift+K): Jump directly to the Next / Previous visible heading and highlight it.
- **`j` / `k`** (or `↑` / `↓`): Scroll smoothly through long documents; when all collapsed sections fit inside the screen, `j`/`k` automatically step between headings so you can press `Enter` or `z` immediately.
- **`Enter`**: When a heading is focused (and no link is active), toggles that heading's fold.
- **Mouse click**: Click any heading row (`▸` / `▾`) to expand or collapse it directly.
- **Auto-unfold**: Jumping via `2:Outline` or matching text inside a collapsed section with `/` automatically expands its ancestor headings.

---

## 5. Complete Keyboard & Mouse Reference

### Navigation & Layout

| Key | Action |
| :--- | :--- |
| `Tab` | Toggle focus between Sidebar and Document |
| `\` or `Ctrl+\` | Toggle Left Sidebar visibility |
| `1` / `2` / `3` / `4` | Switch Sidebar tab: `Files` / `Outline` / `Links` / `Tasks` |
| `j` / `k`, `↑` / `↓` | Scroll down/up (or step items / collapsed headings) |
| `Ctrl+D` / `Ctrl+U` | Half-page down / up |
| `Space` / `PgDn` / `PgUp` | Full-page down / up |
| `g` / `G`, `Home` / `End` | Jump to top / bottom |
| `J` / `K` | Next / Previous Markdown heading |
| `z` / `Z` | Fold/unfold current heading · Fold/unfold all headings |
| `n` / `N` | Next / Previous search match (or cycle Markdown links) |
| `Enter` | Open item / follow active link / toggle focused heading fold |
| `[` / `]` or `H` / `L` | Previous / Next Page, Chapter, or Open Tab |
| `(` / `)` | Navigate Back / Forward in history |
| `x` | Close active tab |

### Vault, Search, Daily Notes & Books

| Key | Action |
| :--- | :--- |
| `p` or `Ctrl+P` | Quick Switcher (fuzzy filename jump) |
| `f` or `Ctrl+F` | Global Full-Text Search (Markdown, code, cached PDFs) |
| `/` | In-Page / In-Document Search |
| `d` / `D` | Open Today's Daily Note / Open Daily Calendar picker |
| `{` / `}` | Previous / Next Daily Note |
| `b` | Toggle Books Library (`a`: filter All/EPUB/PDF, `s`: sort) |
| `<` / `>` / `o` | Flip Markdown companion `.snb` page / Open `.snb` full-screen |
| `V` / `S` / `r` | Switch Vault / Read-Only Sync Circle Info / Reload Vault |

### Graphics, PDF, Notebooks & Preferences

| Key | Action |
| :--- | :--- |
| `m` | Cycle Graphics Mode (`Auto / Kitty / Sextant / Quad / HalfBlk / Braille / 1-bit`) |
| `v` | Toggle PDF **Text** vs **Pixel Page** view |
| `0` | Toggle **Fit-Width** vs **Fit-Page** (or reset zoom to `100%`) |
| `a` | Toggle **Auto-Crop** tightly around handwriting strokes (`.snb` / `.ilp`) |
| `+` / `-` | Zoom in / out on pixel views (PDF, `.snb`, `.ilp`, images) |
| `h` / `j` / `k` / `l` | Pan viewport while zoomed (`> 100%`) |
| `w` | Toggle soft word-wrap in Code / Plain Text views |
| `T` | Toggle Dark / Light theme (session only) |
| `F1` or `M` | Open Built-in Read-Only Operation Manual |
| `?` | Open Settings, Detected TTY Info & Quick Shortcuts overlay |
| `q` or `Ctrl+C` | Quit Silex CLI cleanly |

### GUI-Style Mouse & Clipboard Copy (SGR 1002 + 1006 + OSC 52)

- **Drag-to-Select & Auto-Copy**: Hold left mouse button and drag anywhere inside the document viewport to highlight text cleanly (never bleeds across the sidebar `│` divider). Releasing the mouse automatically copies the selected text to your clipboard via **OSC 52** (works transparently across SSH in Ghostty, Kitty, WezTerm, Alacritty, iTerm2, Foot, Konsole, tmux) plus local `pbcopy`/`wl-copy`/`xclip` fallback on non-SSH sessions.
- **Copy Shortcuts**: `Ctrl+C` copies the active selection without quitting (quits cleanly when no text is selected); `y` copies active selection or focused section; `Y` copies the entire document text; Right-Click copies inside the document; click `[Copy]` on the document/status bar.
- **Full GUI Clickability**: Click every button on the Header (`[☰]`, `[⚙]`, `‹ Date ›`, `[Books]`, document tabs + `×`, `[Vault▾]`, `[×]` Quit), Sidebar (`Files`, `Outline`, `Links`, `Tasks` tabs & rows), Books Library (Folders column, book rows, `[Open]`, `[☰ Outline]`), Document bar (`[‹]`, `[›]`, `[☰ Outline]`, `[Copy]`, PDF/Notebook controls), Status bar (`[q]Quit`), and Overlays (click rows, calendar dates, `[×]`, or outside to dismiss).
- **Retro Gamepad D-Pad (`↑↓←→` + `Enter` + `Esc`)**: Every panel can also be operated purely with arrow keys + `Enter` + `Esc` — press `↑` at the top of the Sidebar list to step into Sidebar Tabs and Top Header, `←`/`→` in Books to move between Folders and Books, and `←`/`→` in EPUB/PDF/Notebooks to flip chapters/pages (`Enter` or `t` opens the TOC).
- **Native Terminal Pass-Through**: Pass `--no-mouse` or toggle `Mouse Mode` inside `?` Settings to hand mouse selection back to the outer terminal emulator at any time.

---

## 6. Read-Only Safety, Windows Notes & Troubleshooting

- **Strict read-only guarantees:** `silex -cli` never writes vault files, never updates `QSettings`, never writes `vaults.json`, and never binds TCP port `48995`. To sync from the command line, run `silex-syncd --sync-once`.
- **Windows (`silex.com` + `silex-cli.exe`):** In Windows Terminal, PowerShell, `cmd.exe`, and Windows OpenSSH Server, typing `silex -cli` resolves directly to `silex.com` (Console subsystem sharing `silex_app.dll`, so double-clicking `silex.exe` never flashes a console window while `silex -cli` inherits full ConPTY/VT input, UTF-8 output, mouse drag-copy via OSC 52 + native Win32 clipboard, and stdout piping). Inside Git Bash / MSYS2, run `silex-cli` from a Windows Terminal or ConPTY host (or use `--dump` for pipes).
- **Tofu boxes (`□`) in Sextant mode:** Only occurs if `--graphics sextant` was forced on a font/terminal without Unicode 13.0 Legacy Computing glyphs (e.g., macOS `Terminal.app` with `Menlo`, or legacy `conhost.exe`). Use `--graphics quad` or `--graphics auto`.
- **Kitty graphics not triggering inside `tmux`:** `tmux` masks the outer terminal by default so Silex falls back safely to pure UTF-8 (`Quad` + `Braille`). Run directly over `ssh` in Ghostty/Kitty/WezTerm, or test with `--graphics quad` / `--graphics sextant`.
- **Slow SSH link:** Switch to `--graphics quad` or `--graphics braille` for ~5–20 KB pure-UTF-8 frames with Neovim-grade responsiveness.
