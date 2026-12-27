<p align="center">
  <img src="docs/assets/silexnib.svg" width="84" height="84" alt="Silex logo" />
</p>

<h1 align="center">Silex</h1>

<p align="center">
  <strong>Pure-Native Offline Markdown, Daily Notes, EPUB/PDF Books, Physical Handwriting Notebooks &amp; Zero-Server mTLS 1.3 Sync — Completely Free.</strong>
</p>

<p align="center">
  English ·
  <a href="readme/README.zh-TW.md">繁體中文（台灣）</a> ·
  <a href="readme/README.ja.md">日本語</a> ·
  <a href="readme/README.ko.md">한국어</a> ·
  <a href="readme/README.de.md">Deutsch</a>
</p>

<p align="center">
  <a href="https://keithxc.github.io/silexnib/"><strong>Product Website &amp; Download Hub</strong></a> ·
  <a href="https://github.com/keithxc/silexnib/releases">Desktop Releases</a> ·
  <a href="https://keithxc.github.io/silexnib/#dl-android">Google Play Beta (Android)</a> ·
  <a href="https://apps.apple.com/app/silexnib/id6839505185">Apple App Store (SilexNib)</a> ·
  <a href="spec/FORMAT.md">Open Format (ILP1 / .snb)</a> ·
  <a href="https://keithxc.github.io/silexnib/privacy.html">Privacy</a> ·
  <a href="https://keithxc.github.io/silexnib/support.html">Support</a>
</p>

<p align="center">
  <a href="https://keithxc.github.io/silexnib/">
    <img src="docs/assets/hero-ecosystem.png" width="100%" alt="Silex across macOS/Linux Desktop, iPad Pro (Metal Handwriting), and iPhone 17 Pro Cosmic Orange (Offline Books Library)" />
  </a>
</p>

---

## Overview

**Silex** is a **100% pure-native**, offline-first personal knowledge base, e-book reader, PDF annotator, and physical page-by-page handwriting notebook across **macOS, Linux, Windows, Android, iPadOS, and iOS**.

- **Zero Electron · Zero WebView · Zero JavaScript Runtime**: Built with a shared pure **C++20 core**, **Qt 6 Widgets** on macOS, Linux & Windows, **Kotlin + OpenGL ES 3.0 + JNI** on Android, and **Swift + UIKit + Metal + TextKit 2 + PDFKit** on iPad & iPhone.
- **100% Free Forever**: No subscriptions, no ads, no accounts, no telemetry, and no cloud lock-in.
- **Your Files Stay Yours**: Standard UTF-8 Markdown (`.md`), portable per-note asset bundles (`./<note>.assets/`), standard EPUB 2/3 & ISO 32000-1 PDF files, plain-text/code files, and **openly documented CC0 handwriting formats (`ILP1` & `*.snb/`)**.

---

## Real-World Performance & Resource Efficiency

Measured on the **exact same 2,383-file / 1.88 GB local vault** (`1,134` Markdown notes, `480` EPUB books, `112` PDFs, `394` images, code files, and `3` handwritten `.snb` notebooks) on **AMD Ryzen 7 7840U (NixOS KDE Wayland)** and **Apple M4 (macOS)**:

<p align="center">
  <img src="docs/assets/benchmark-obsidian-vs-silex.svg" width="100%" alt="Silex vs Obsidian Real-World Benchmark" />
</p>

| Metric (Real 2,383-File / 1.88 GB Vault) | **Silex 1.0 (GUI)** | **Silex (BG Sync)** | **Obsidian 1.13.7 (Electron 43)** | Difference |
| --- | :---: | :---: | :---: | :---: |
| **OS Processes** | **1** | **1** | 7 | **7× fewer** |
| **Total RSS Memory** | **202.9 MB** | **178.1 MB** | 1,039.4 MB | **5.1× lower** |
| **Proportional RAM (PSS)** | **164.5 MB** | **91.2 MB** | 625.2 MB | **3.8×–6.9× lower** |
| **Private Dirty RAM** | **146.8 MB** | **66.7 MB** | 442.2 MB | **3.0×–6.6× lower** |
| **OS Threads / Open FDs** | **17 / 40** | **15 / 33** | 116 / 302 | **6.8×–7.6× fewer** |
| **App Core Binaries (Excl. Runtime & Tailscale)** | **~13 MB** Linux / **~10 MB** macOS | **~5.5 MB** iOS (+ `~18–20 MB` TSNetKit) | 26 MB (`app.asar`) | **2.0×–4.7× smaller core** |
| **Self-Contained Package (Bundled Libs + Tailscale)** | **28 MB** Win Setup / **62–63 MB** Linux (**114 MB** universal AppImage w/ private glibc) | **65 MB** `.zip` / **81 MB** `.dmg` (110–177 MB unpacked) | 341 MB unpacked (Electron) | **2.0×–3.1× smaller** |
| **iPad & iPhone App Store Download** | **24.1 MB** (Universal iOS: `~5.5 MB` OS-native core + `~18 MB` TSNetKit) | — | — | **Zero WebView · OS native** |
| **Quick Switcher (`Cmd/Ctrl+P`)** | **0.84 ms** (M4) / **1.49 ms** (Ryzen 7) | — | — | Sub-millisecond |
| **Global Full-Text Search (1,134 `.md`)** | **2.76 ms** (M4) / **8.62 ms** (Ryzen 7) | — | — | Instant |
| **Open EPUB 3 Book / Chapter Decode** | **0.31 ms** / **0.07 ms** (M4) | — | — | Pure native C++20 |
| **Books Library Open (592 EPUB + PDF)** | **41.7 ms** (M4) | — | — | 2-tier cover cache |

---

## Multi-Platform Support & Zero-Server mTLS 1.3 Sync

<p align="center">
  <img src="docs/assets/architecture-sync-mesh.svg" width="100%" alt="Silex 6-Platform Zero-Server mTLS 1.3 Sync Architecture" />
</p>

### Built-In Peer-to-Peer Sync Circle (LAN / Tailscale)
- **Zero Cloud Servers · Zero Accounts**: Devices synchronize directly over your local Wi-Fi/LAN or private Tailscale network using **Mutual TLS 1.3 (`TLS_AES_256_GCM_SHA384`)**.
- **Pinned SHA-256 QR Pairing**: Scan a one-time QR code (in-app or straight from the iOS System Camera via `silex://`) with explicit SHA-256 certificate fingerprint verification before binding.
- **Sub-Second QuickPush**: Warm persistent channels propagate edits and handwriting sketches across a 6-device mesh in **`< 400 ms`**.
- **Lossless Handwriting CRDT**: Concurrent strokes inside `*.snb/pages/*.ilp` and `notebook.json` merge monotonically using 128-bit IDs + HLC timestamps + tombstones — zero blind overwrites.
- **100% Clean Vaults**: Every vault folder stays pure user files with **zero `.silex/` hidden config** — all sync identities, peer circles, and `0600` manifests live strictly in OS application state directories.
- **Black-Hole Circuit Breaker**: Automatically halts sync if an unmounted volume or empty folder causes `> 80%` of files to vanish.

<p align="center">
  <img src="docs/assets/desktop-sync-circle.png" width="46%" alt="Silex Desktop mTLS 1.3 Sync Circle" />
  &nbsp;
  <img src="docs/assets/ipad-sync-settings.png" width="29%" alt="Silex iPad Pro Sync Settings" />
  &nbsp;
  <img src="docs/assets/iphone-sync-settings.png" width="19%" alt="Silex iPhone 17 Pro Cosmic Orange Sync Settings" />
</p>

| Platform | Engine | Capabilities |
| --- | --- | --- |
| **macOS (Apple Silicon)** | Pure C++20 + Qt 6 + AppKit + PDFKit | Live Preview Markdown, Daily Notes + companion `.snb`, Books EPUB 2/3 & native PDF editor, mouse/KB `.snb` editing, `silex -cli` SSH viewer, tray background mTLS 1.3 sync |
| **Linux (Wayland / X11 · x86_64 & ARM64)** | Pure C++20 + Qt 6 + PDFium | Full desktop parity, frameless native chrome, Fcitx5 CJK IME, `67 MB` systemd background sync daemon, `silex -cli` SSH viewer, DEB/RPM/Arch/AppImage/Nix (`x86_64` & `aarch64`) |
| **Windows 10/11 (x86_64 & ARM64)** | Pure C++20 + Qt 6 + PDFium + ConPTY | Full desktop parity, ConPTY `silex -cli` (`silex.com`), embedded Tailscale (`tsnetkit.dll`), one-click Windows Defender Firewall allow, `silex://` QR handler, zero-UAC NSIS Setup (`28 MB` x64 / `31 MB` ARM64) & Portable ZIP (`38 MB` x64 / `47 MB` ARM64) |
| **Android (arm64)** | Pure C++20 + Kotlin + OpenGL ES 3.0 + JNI | Full S Pen handwriting with layers, Live Preview Markdown + companion `.snb`, Niagara Daily Journal Index, Books EPUB/PDF, native PDFium, Gallery & QR/LAN/Tailscale mTLS 1.3 sync (`~20 MB` Play / `36.6 MB` signed APK) |
| **iPadOS (iPad)** | Pure C++20 + Swift + UIKit + Metal + TextKit 2 + PDFKit | Flagship Apple Pencil page-by-page handwriting (`~0%` idle CPU), Live Preview Markdown, Daily Notes + companion `.snb`, Books EPUB 3, PDF Pencil annotations, QR mTLS 1.3 sync |
| **iOS (iPhone)** | Pure C++20 + Swift + UIKit + Metal + TextKit 2 + PDFKit | Compact one-handed Markdown, Daily Notes, Books EPUB 3, PDF & search, QR mTLS 1.3 sync; `.snb`/`.ilp` notebooks open safely in **view-only + PDF/`.xopp` export** mode |

---

## First-Run Onboarding, Illustrated Guide & LAN Click-to-Pair

<p align="center">
  <img src="docs/assets/desktop-onboarding.png" width="48%" alt="Silex First-Run Welcome Onboarding" />
  &nbsp;
  <img src="docs/assets/desktop-user-guide.png" width="48%" alt="Silex Built-In Illustrated User Guide" />
</p>
<p align="center">
  <img src="docs/assets/desktop-unified-settings.png" width="48%" alt="Silex Unified Sidebar Settings" />
  &nbsp;
  <img src="docs/assets/desktop-sync-lan.png" width="48%" alt="Silex Receive QR and Nearby LAN Click-to-Pair" />
</p>

---

## Daily Notes & Companion Handwriting Sketches

- **Year-Archived Daily Notes**: Drop-in `00_journal/YYYY/YYYY-MM-DD.md` layout with optional `00_journal/template.md` expansion (`{{date:YYYY-MM-DD}}`, `{{date:dddd}}`), Draft-on-Open lazy creation, and single-click heatmap calendar stepping.
- **Pure-Native Live Preview**: Native GFM tables, callouts, clickable tasks + Tasks Rollup sidebar, syntax highlighting for 26+ languages, `[[wikilinks]]` with automatic link updates on rename/move, and portable per-note assets (`./<note>.assets/`).
- **Borderless Companion Sketches**: Any sibling `<note>.snb` automatically renders borderlessly right below its Markdown note across all 6 platforms — sketch ideas with Apple Pencil or S Pen and read them seamlessly under your Daily Note on macOS, Linux, Windows, Android, iPad, and iPhone.

<p align="center">
  <img src="docs/assets/desktop-daily-note.png" width="48%" alt="Silex Desktop Daily Note Live Preview" />
  &nbsp;
  <img src="docs/assets/desktop-daily-sketch.png" width="48%" alt="Silex Companion Sketch Below Daily Note" />
</p>
<p align="center">
  <img src="docs/assets/preview-markdown-ipad.png" width="44%" alt="Silex iPad Pro Daily Note and Companion Sketch" />
  &nbsp;&nbsp;
  <img src="docs/assets/iphone-daily-note.png" width="28%" alt="Silex iPhone 17 Pro Cosmic Orange Daily Note" />
</p>

---

## Built-In Books Library & Pure-Native EPUB 2/3 + PDF Reader

- **Zero-WebView EPUB 2/3 Engine**: Built completely in C++20 (`EpubBook`) + Qt / TextKit 2 — opens books in **`0.31 ms`** and decodes chapters in **`0.07 ms`**.
- **6-Dimension Personal Library**: Browse your vault's EPUB & PDF books by **All / Reading / Folders / Authors / Format / Language**, with Cover Grid & Compact List layouts, vault-scoped folder picker, 2-tier disk/memory cover cache, and Bauhaus fallback covers.
- **Editorial Reading & Quote-to-Note**: 5 paper themes (including Warm Paper & Soft Dark), Latin + CJK font stacks, margins/spacing/indent controls, collapsible multi-level TOC, rich `#fragment` bookmarks, async full-book search, and one-click **Quote-to-Note** straight into your Daily Note.
- **First-Class Native PDF Editor**: Standard ISO 32000-1 highlights, underlines, sticky notes, FreeText callouts, Apple Pencil vector `/Ink`, and page organizer saved atomically inside the PDF with zero hidden sidecars.

<p align="center">
  <img src="docs/assets/desktop-books-library.png" width="48%" alt="Silex Desktop Books Library" />
  &nbsp;
  <img src="docs/assets/desktop-epub-reader.png" width="48%" alt="Silex Desktop Pure-Native EPUB 3 Reader" />
</p>
<p align="center">
  <img src="docs/assets/ipad-books-library.png" width="25%" alt="Silex iPad Pro Books Library" />
  &nbsp;
  <img src="docs/assets/ipad-epub-reader.png" width="25%" alt="Silex iPad Pro EPUB 3 Reader" />
  &nbsp;
  <img src="docs/assets/ipad-pdf-editor.png" width="25%" alt="Silex iPad Pro Native PDF Editor" />
  &nbsp;
  <img src="docs/assets/iphone-epub-reader.png" width="17%" alt="Silex iPhone 17 Pro Cosmic Orange EPUB 3 Reader" />
</p>

---

## Physical Page-by-Page Handwriting Notebooks (`*.snb/` + `ILP1`)

- **Real Paper, Not an Infinite Void**: Fixed paper presets (`A5`, `B5`, `A4`, `iPad 3:4`) with `Grid`, `Ruled`, `Dotted`, and `Blank` templates and discrete pages (`pages/<pageId>.ilp`).
- **Flagship Apple Pencil, S Pen & Desktop Parity**: Non-blocking triple-buffered Metal ink on iPad (`~0%` idle CPU), OpenGL ES 3.0 S Pen ink on Android, pressure-sensitive fountain pen, gel pen, brush, highlighter, lasso move, text blocks, vector layers, and full mouse/keyboard/stylus editing on macOS, Linux & Windows.
- **Open Interoperability**: One-click export to **multi-page vector PDF (`.pdf`)** and **Xournal++ (`.xopp`)**.

<p align="center">
  <img src="docs/assets/desktop-notebook.png" width="48%" alt="Silex Desktop Handwriting Notebook" />
  &nbsp;
  <img src="docs/assets/preview-notebook-ipad.png" width="29%" alt="Silex iPad Pro Physical Handwriting Notebook" />
  &nbsp;
  <img src="docs/assets/iphone-notebook.png" width="18%" alt="Silex iPhone 17 Pro View-Only Notebook" />
</p>

### Open Handwriting Specification (CC0 1.0 Public Domain)

While Silex's application binaries are distributed free of charge with proprietary source code, **the handwriting file formats (`ILP1` `*.ilp` and `*.snb/`) are completely open and dedicated to the Public Domain ([CC0 1.0](LICENSE-SPEC))**:

- Full binary & JSON specification (v1.1): **[`spec/FORMAT.md`](spec/FORMAT.md)** + JSON Schema **[`spec/notebook.schema.json`](spec/notebook.schema.json)**
- Single-header pure C99 `ILP1` page codec & CRDT merger (`stb` style, zero dependencies): **[`spec/ilp1.h`](spec/ilp1.h)** (tests: [`spec/ilp1_test.c`](spec/ilp1_test.c))
- Single-header pure C99 `*.snb/` notebook manifest codec & CRDT merger (`stb` style, zero dependencies): **[`spec/snb.h`](spec/snb.h)** (tests: [`spec/snb_test.c`](spec/snb_test.c))
- Zero-dependency Python 3 CLI & library (`inspect`, `snb-create`, `snb-validate`, `snb-merge`, `snb-export-svg`, `snb-export-xopp`): **[`spec/ilp1_tool.py`](spec/ilp1_tool.py)**

We warmly encourage other Markdown editors, handwriting apps, sync tools, and converters to read, write, and interoperate with `ILP1` and `*.snb/`!

---

## Downloads, Homebrew & Nix Binary Installation

- **Headless SSH Terminal Viewer (`silex -cli`)**: Browse your entire vault locally or over SSH with zero X11/Wayland/AppKit dependency — strictly read-only, GUI-style mouse clicks + drag-to-copy (OSC 52 + local clipboard), retro D-Pad (`↑↓←→` + `Enter` + `Esc`), Books folder picker & EPUB TOC, SSH-probed two-layer graphics (Kitty native + pure-UTF-8 Sextant/Quadrant/Braille), and a 5-language collapsible Manual. See **[`spec/CLI.md`](spec/CLI.md)**.
- **Product Website & Interactive Download Hub**: **[keithxc.github.io/silexnib](https://keithxc.github.io/silexnib/#download)**
- **iPad & iPhone (Universal `24.1 MB`)**: Available on the **[Apple App Store](https://apps.apple.com/app/silexnib/id6839505185)** (listed as **SilexNib**; installs as **Silex**) — actual **`24.1 MB`** download (`~5.5 MB` pure-native UIKit/Metal/PDFKit app core with zero WebView + `~18 MB` optional built-in Tailscale `TSNetKit`)
- **Android (`arm64-v8a`, Android 8.0+ / API 26+)**: Pure-native Kotlin + OpenGL ES 3.0 + C++20 `libsilex_core` + native PDFium + embedded Tailscale with S Pen handwriting, Live Preview Markdown, Niagara Daily Journal Index, Books EPUB/PDF, Gallery & Layers, and QR/LAN/Tailscale mTLS 1.3 sync:
  - **Google Play Closed Testing (Beta, `~20 MB`)**: **1)** Join the public **[Silex Android Testers Google Group](https://groups.google.com/g/silex-android-testers)** → **2)** Opt in and install **[Silex on Google Play](https://play.google.com/apps/testing/com.keithxc.silex)**
  - **Direct Signed APK (`36.6 MB`)**: Download **`Silex-<ver>-android-arm64.apk`** from **[GitHub Releases](https://github.com/keithxc/silexnib/releases/latest)**
- **macOS (Apple Silicon, macOS 14+)**:
  - **Homebrew Cask** (installs signed & notarized `Silex.app` plus `silex` and `silex-syncd` CLI commands):
    ```bash
    brew install --cask keithxc/tap/silex
    ```
  - **Direct Download**: Signed & notarized self-contained `.dmg` (`81 MB`) or `.zip` (`65 MB`) from **[GitHub Releases](https://github.com/keithxc/silexnib/releases/latest)** — bundles Qt 6, ICU, and embedded Tailscale (`TSNetKit`) for zero-dependency macOS compatibility
- **Windows 10/11 (`x86_64` & `ARM64`)**: Download per-user NSIS Setup **`Silex-<ver>-windows-{x86_64,arm64}-setup.exe`** (`28 MB` x64 / `31 MB` ARM64, zero UAC, adds User `PATH` & `silex://` handler) or self-contained **`Silex-<ver>-windows-{x86_64,arm64}-portable.zip`** (`38 MB` x64 / `47 MB` ARM64) from **[GitHub Releases](https://github.com/keithxc/silexnib/releases/latest)** — includes `silex.exe` GUI, `silex.com` / `silex-cli.exe` ConPTY terminal workbench, `silex-syncd.exe`, PDFium, shared `tsnetkit.dll`, and one-click Windows Defender Firewall allow
- **Linux (`x86_64` & `aarch64` / ARM64)**: Download self-contained cross-distro packages from **[GitHub Releases](https://github.com/keithxc/silexnib/releases/latest)** — native packages (`62–63 MB` x86_64 / `59–61 MB` ARM64, `glibc >= 2.39`) bundle Qt 6, PDFium, ICU, and embedded Tailscale (`TSNetKit`), while the Universal AppImage (`114 MB` x86_64 / `111 MB` ARM64) additionally bundles private glibc & Mesa via `sharun` for older & newer distros alike (verified on Ubuntu 22.04+):
  - **Universal AppImage (any `x86_64` or `aarch64` distro)**: `Silex-<ver>-{x86_64,aarch64}.AppImage` (`114 MB` / `111 MB`, self-contained private glibc via `sharun`, `chmod +x` and run)
  - **Debian / Ubuntu / Mint / Pop!_OS**: `silex_<ver>_{amd64,arm64}.deb` (`63 MB` / `61 MB`)
  - **Fedora / openSUSE / RHEL / Bazzite**: `silex-<ver>.{x86_64,aarch64}.rpm` (`63 MB` / `61 MB`)
  - **Arch / Arch Linux ARM / CachyOS / Manjaro**: `silex-<ver>-{x86_64,aarch64}.pkg.tar.zst` (`62 MB` / `59 MB`)
  - **Portable tarball**: `silex-<ver>-linux-{x86_64,aarch64}.tar.gz` (`62 MB` / `59 MB`)
- **NixOS / nix-darwin / Home Manager (Prebuilt Binary Flake — `x86_64-linux`, `aarch64-linux`, `aarch64-darwin`)**:
  ```bash
  # Run directly without compiling from source
  nix run github:keithxc/silexnib
  ```
  Or add `inputs.silex.url = "github:keithxc/silexnib";` to your system flake and enable `services.silex.enable = true;` (`nixosModules.silex` / `darwinModules.silex`) or `programs.silex.enable = true;` (`homeManagerModules.silex`).
- **License & Notices**: Free proprietary binaries ([LICENSE](LICENSE)); third-party open-source attributions including dynamically linked Qt 6 (LGPL-3.0) and PDFium (Apache-2.0/BSD-3-Clause) in [THIRD_PARTY_LICENSES.md](THIRD_PARTY_LICENSES.md).
- **UI Languages**: Strictly 5 languages — English (`en`), Taiwan Traditional Chinese (`zh-TW`), Japanese (`ja`), Korean (`ko`), and German (`de`).
- **Privacy & Support**: [Privacy Policy](https://keithxc.github.io/silexnib/privacy.html) · [Support & FAQ](https://keithxc.github.io/silexnib/support.html) · [Report an Issue](https://github.com/keithxc/silexnib/issues)
