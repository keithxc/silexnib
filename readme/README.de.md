<p align="center">
  <img src="../docs/assets/silexnib.svg" width="84" height="84" alt="Silex Logo" />
</p>

<h1 align="center">Silex</h1>

<p align="center">
  <strong>Offline-Markdown, seitenbasierte Handschrift-Notizbücher & serverlose Synchronisierung — komplett gratis.</strong>
</p>

<p align="center">
  <a href="../README.md">English</a> ·
  <a href="README.zh-TW.md">繁體中文（台灣）</a> ·
  <a href="README.ja.md">日本語</a> ·
  <a href="README.ko.md">한국어</a> ·
  Deutsch
</p>

<p align="center">
  <a href="https://keithxc.github.io/silexnib/"><strong>Webseite &amp; Download-Hub</strong></a> ·
  <a href="https://github.com/keithxc/silexnib/releases">Releases</a> ·
  <a href="https://keithxc.github.io/silexnib/#dl-android">Google Play Beta (Android)</a> ·
  <a href="https://apps.apple.com/app/silexnib/id6839505185">App Store (SilexNib)</a> ·
  <a href="../spec/FORMAT.md">Offenes Handschrift-Format (ILP1 / .snb)</a> ·
  <a href="https://keithxc.github.io/silexnib/privacy.html">Datenschutz</a> ·
  <a href="https://keithxc.github.io/silexnib/support.html">Support</a>
</p>

<p align="center">
  <a href="https://keithxc.github.io/silexnib/">
    <img src="../docs/assets/hero-ecosystem.png" width="100%" alt="Silex auf Desktop, iPad Pro und iPhone 17 Pro" />
  </a>
</p>

---

## Überblick

**Silex** ist eine **100 % native**, offline-orientierte Wissensdatenbank und Handschrift-Notizbuch-App für **macOS, Linux, Windows, Android, iPadOS und iOS**.

- **Kein Electron, kein WebView, keine JS-Laufzeit**: Kompilierter C++20-Kern, Qt 6 Widgets (macOS / Linux / Windows), Kotlin + OpenGL ES 3.0 (Android) sowie UIKit + Metal + PDFKit + Network.framework (iPad & iPhone).
- **Dauerhaft kostenlos**: Keine Abos, keine Werbung, kein Konto, keine Telemetrie.
- **Volle Datenhoheit**: Reines UTF-8-Markdown (`.md`), portable Anhangsordner (`./<Notiz>.assets/`), Klartext/Code, PDFs und **offen dokumentierte Handschrift-Formate (`ILP1` & `*.snb/`)**.


---

## Praxis-Benchmark · Multi-Plattform mTLS-1.3-Sync · Einblicke

<p align="center">
  <img src="../docs/assets/benchmark-obsidian-vs-silex.svg" width="100%" alt="Silex vs Obsidian Benchmark" />
</p>
<p align="center">
  <img src="../docs/assets/architecture-sync-mesh.svg" width="100%" alt="6-Platform Zero-Server mTLS 1.3 Sync" />
</p>
<p align="center">
  <img src="../docs/assets/desktop-daily-note.png" width="48%" alt="Daily Notes" />&nbsp;
  <img src="../docs/assets/desktop-books-library.png" width="48%" alt="Books Library" />
</p>
<p align="center">
  <img src="../docs/assets/ipad-epub-reader.png" width="38%" alt="EPUB 3 Reader" />&nbsp;
  <img src="../docs/assets/preview-notebook-ipad.png" width="38%" alt="Handwriting Notebook" />&nbsp;
  <img src="../docs/assets/iphone-daily-note.png" width="20%" alt="iPhone Daily Note" />
</p>
<p align="center">
  <img src="../docs/assets/desktop-onboarding.png" width="48%" alt="First-Run Onboarding" />&nbsp;
  <img src="../docs/assets/desktop-sync-lan.png" width="48%" alt="LAN Click-to-Pair" />
</p>

## Highlights

- **Native Live-Vorschau & Tagesnotizen**: GFM-Tabellen, Callouts, Syntax-Highlighting für 26+ Sprachen, `[[Wikilinks]]` mit automatischer Link-Aktualisierung beim Umbenennen.
- **Seitenbasierte Handschrift-Notizbücher (`*.snb/` + `ILP1`)**: Feste Papierformate (A5 / B5 / A4 / iPad 3:4). Auf dem iPad ereignisgesteuertes Metal-Rendering (~0 % Leerlauf-CPU) mit Apple Pencil; auf dem iPhone schreibgeschützte Ansicht & Export als Vektor-PDF oder Xournal++ (`.xopp`).
- **Serverlose mTLS-1.3-Synchronisierung (LAN / Tailscale)**: Einmal-QR-Code-Kopplung mit Zertifikats-Fingerabdruck-Pinning. iPad/iPhone nutzen automatisch den privaten App-Speicher, PC nutzt standardmäßig `~/silex/<Tresor>` inklusive Tresor-Umzug, Hintergrund-Synchronisierungsschalter (nach Kopplung automatisch aktiv, manuell oder deklarativ via Nix steuerbar) und Schutz vor Massenlöschung.

## Offenes Handschrift-Protokoll — Kompatibilität willkommen

Die Silex-Anwendung ist kostenlos nutzbar (Quellcode proprietär), während **die Dateiformate `ILP1` und `*.snb/` vollständig offen unter [CC0 1.0 Public Domain](../LICENSE-SPEC) stehen**:

- Spezifikation (v1.1): [`spec/FORMAT.md`](../spec/FORMAT.md) · JSON-Schema: [`spec/notebook.schema.json`](../spec/notebook.schema.json)
- Single-Header-C99-Codecs & CRDT-Merger (`stb`-Stil, ohne Abhängigkeiten): [`spec/ilp1.h`](../spec/ilp1.h) · [`spec/snb.h`](../spec/snb.h)
- Python-3-CLI & Referenzparser (Erstellen, Prüfen, Mergen, SVG / `.xopp`-Export): [`spec/ilp1_tool.py`](../spec/ilp1_tool.py)

Andere Apps und Konverter sind herzlich eingeladen, `ILP1` und `*.snb/` zu unterstützen.

## Downloads, Homebrew & Nix-Binärinstallation

- **Headless-SSH-Terminal-Viewer (`silex -cli`)**: Ohne GUI, strikt schreibgeschützt, mit Mausklick & Drag-to-Copy (OSC 52), Retro-Steuerkreuz, Bücher-Ordnern & EPUB-TOC, Zweischicht-Grafik und 5-Sprachen-Handbuch ([`spec/CLI.md`](../spec/CLI.md))
- **iPad / iPhone (`24,1 MB` im App Store)**: [Apple App Store](https://apps.apple.com/app/silexnib/id6839505185) (im Store als **SilexNib** gelistet; installiert als **Silex** — ca. `5,5 MB` nativer UIKit-/Metal-/PDFKit-Kern ohne WebView + ca. `18 MB` optionales integriertes Tailscale)
- **Android (`arm64-v8a`, ab Android 8.0)**: Natives Kotlin + OpenGL ES 3.0 + C++20 + natives PDFium + integriertes Tailscale mit S-Pen-Handschrift, Niagara-Tagebuch-Index, Galerie/Ebenen und QR-/LAN-/Tailscale-mTLS-1.3-Sync:
  - **Google Play Geschlossener Test (Beta, ca. `20 MB`)**: **1)** Offener **[Silex Android Testers Google Group](https://groups.google.com/g/silex-android-testers)** beitreten → **2)** **[Auf Google Play als Tester anmelden &amp; Silex installieren](https://play.google.com/apps/testing/com.keithxc.silex)**
  - **Signierte APK direkt laden (`36,6 MB`)**: `Silex-<ver>-android-arm64.apk` über [GitHub Releases](https://github.com/keithxc/silexnib/releases/latest)
- **macOS Homebrew (Apple Silicon · macOS 14+)**: `brew install --cask keithxc/tap/silex` (installiert notarisierte `Silex.app` samt `silex` / `silex-syncd` CLI)
- **macOS / Linux / Windows (`x86_64` & `ARM64`)**: Eigenständige Offline-Pakete (inkl. integriertem Tailscale) über [GitHub Releases](https://github.com/keithxc/silexnib/releases/latest): macOS `.dmg` (`81 MB`) / `.zip` (`65 MB`), Windows 10/11 Benutzer-Setup `.exe` (x64 `28 MB` / ARM64 `31 MB`, ohne Admin-Zwang) / Portable `.zip` (x64 `38 MB` / ARM64 `47 MB`, inkl. ConPTY-CLI & Ein-Klick-Firewall-Freigabe), universelles eigenständiges `.AppImage` (x86_64 `114 MB` / aarch64 `111 MB` inkl. privater glibc via `sharun` — läuft ab Ubuntu 22.04+) sowie für `glibc >= 2.39` `.tar.gz` & `.pkg.tar.zst` (`62 MB` / `59 MB`) / `.deb` & `.rpm` (`63 MB` / `61 MB`)
- **NixOS / nix-darwin / Home Manager (`x86_64-linux` / `aarch64-linux` / `aarch64-darwin`)**: `nix run github:keithxc/silexnib` (inkl. `nixosModules.silex`, `darwinModules.silex`, `homeManagerModules.silex`)
- **Lizenz**: Kostenlose proprietäre Binärpakete ([LICENSE](../LICENSE)), Drittanbieter-Hinweise in [THIRD_PARTY_LICENSES.md](../THIRD_PARTY_LICENSES.md)
- Feedback & Fehlerberichte: [GitHub Issues](https://github.com/keithxc/silexnib/issues)
