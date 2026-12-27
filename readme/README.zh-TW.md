<p align="center">
  <img src="../docs/assets/silexnib.svg" width="84" height="84" alt="Silex 標誌" />
</p>

<h1 align="center">Silex</h1>

<p align="center">
  <strong>離線本地 Markdown、實體分頁手寫筆記本與零伺服器跨裝置同步 — 完全免費。</strong>
</p>

<p align="center">
  <a href="../README.md">English</a> ·
  繁體中文（台灣） ·
  <a href="README.ja.md">日本語</a> ·
  <a href="README.ko.md">한국어</a> ·
  <a href="README.de.md">Deutsch</a>
</p>

<p align="center">
  <a href="https://keithxc.github.io/silexnib/"><strong>官方網站與下載中心</strong></a> ·
  <a href="https://github.com/keithxc/silexnib/releases">桌面下載</a> ·
  <a href="https://keithxc.github.io/silexnib/#dl-android">Google Play 測試（Android）</a> ·
  <a href="https://apps.apple.com/app/silexnib/id6839505185">Apple App Store（SilexNib）</a> ·
  <a href="../spec/FORMAT.md">開放手寫格式規範（ILP1 / .snb）</a> ·
  <a href="https://keithxc.github.io/silexnib/privacy.html">隱私權政策</a> ·
  <a href="https://keithxc.github.io/silexnib/support.html">支援與常見問題</a>
</p>

<p align="center">
  <a href="https://keithxc.github.io/silexnib/">
    <img src="../docs/assets/hero-ecosystem.png" width="100%" alt="Silex 涵蓋 macOS/Linux 桌面端、iPad Pro 實體手寫與 iPhone 17 Pro 經典橙書架" />
  </a>
</p>

---

## 簡介

**Silex** 是一款 **100% 純原生編譯**、離線優先的跨裝置個人知識庫與手寫筆記本，涵蓋 **macOS、Linux、Windows、Android、iPadOS 與 iOS**。

- **零 Electron、零 WebView、零 JavaScript 執行期**：以純 C++20、Qt 6 Widgets（macOS / Linux / Windows）、Kotlin + OpenGL ES 3.0（Android）與 UIKit + Metal + PDFKit + Network.framework（iPad / iPhone）打造。
- **永久免費**：無訂閱、無廣告、無帳號登入、無遙測追蹤、無雲端鎖定。
- **資料永遠屬於你**：標準 UTF-8 Markdown（`.md`）、可攜式單篇附件資料夾（`./<筆記名>.assets/`）、標準 EPUB 2/3 與 ISO 32000-1 PDF、純文字/程式碼，以及**完全公開的手寫格式（`ILP1` 與 `*.snb/`）**。

---

## 實測效能與資源佔用（Silex vs Obsidian）

於同一台 **AMD Ryzen 7 7840U（NixOS KDE Wayland）** 與 **Apple M4（macOS）** 載入同一份 **2,383 個檔案 / 1.88 GB 真實知識庫**（1,134 篇 Markdown、480 本 EPUB、112 份 PDF、394 張圖片、3 本 `.snb` 手寫本）實測：

<p align="center">
  <img src="../docs/assets/benchmark-obsidian-vs-silex.svg" width="100%" alt="Silex vs Obsidian 實測效能對比" />
</p>

- **記憶體與安裝體積構成**：桌面 GUI 僅 **1 個程序、RSS 202.9 MB、PSS 164.5 MB**（背景同步模式 PSS 僅 **91.2 MB** / Private Dirty **66.7 MB**），對比 Obsidian 1.13.7（Electron 43）的 **7 個程序、RSS 1,039.4 MB、PSS 625.2 MB**，記憶體低 **3.8–6.9 倍**。體積方面完全透明：
  - **iPad & iPhone App Store 通用安裝包**：實測 **`24.1 MB`**（約 **`5.5 MB`** 純原生主體直接呼叫系統 UIKit / Metal / TextKit 2 / PDFKit、零 WebView ＋ 約 **`18 MB`** 內建可選 Tailscale 遠端同步引擎 `TSNetKit`）
  - **原生應用主體（不含運行庫與內建 Tailscale）**：iOS 約 **`5.5 MB`**、macOS 約 **`10 MB`**、Linux 約 **`13 MB`**
  - **桌面跨版本離線獨立安裝包**（內建 Qt 6 + PDFium + ICU 與可選 Tailscale `TSNetKit` 以便免依賴雙擊執行）：Windows 安裝包 **`28 MB`** / 可攜包 **`38 MB`**（解壓 `110 MB`）、Linux 發行版套件 **`62–63 MB`**（解壓 `171 MB`；通用自包含 AppImage 另含私有 glibc 與 Mesa 為 **`114 MB`**，可於 Ubuntu 18.04 / 22.04+ 直接執行）、macOS **`.zip` `65 MB` / `.dmg` `81 MB`**（對比 Electron 解壓 `341 MB` 仍精簡 **2.0–3.1 倍**）
- **操作延遲**：快速切換 `0.84 ms`、全庫全文搜尋 `2.76 ms`、開啟 EPUB 3 電子書 `0.31 ms`、載入 592 本書架 `41.7 ms`、6 裝置端對端即時同步 `< 400 ms`。

---

## 跨平台支援與零伺服器 mTLS 1.3 同步

<p align="center">
  <img src="../docs/assets/architecture-sync-mesh.svg" width="100%" alt="六平台零伺服器 mTLS 1.3 同步架構" />
</p>

<p align="center">
  <img src="../docs/assets/desktop-sync-circle.png" width="46%" alt="桌面端 mTLS 1.3 同步設定" />
  &nbsp;
  <img src="../docs/assets/ipad-sync-settings.png" width="29%" alt="iPad Pro 同步設定" />
  &nbsp;
  <img src="../docs/assets/iphone-sync-settings.png" width="19%" alt="iPhone 17 Pro 同步設定" />
</p>

---

## 每日日記、書籍閱讀與實體分頁手寫

<p align="center">
  <img src="../docs/assets/desktop-onboarding.png" width="48%" alt="初次啟動引導畫面" />
  &nbsp;
  <img src="../docs/assets/desktop-user-guide.png" width="48%" alt="內建圖文操作手冊" />
</p>
<p align="center">
  <img src="../docs/assets/desktop-unified-settings.png" width="48%" alt="統一左側設定面板" />
  &nbsp;
  <img src="../docs/assets/desktop-sync-lan.png" width="48%" alt="區網裝置點擊配對與接收 QR" />
</p>
<p align="center">
  <img src="../docs/assets/desktop-daily-note.png" width="48%" alt="桌面端每日日記即時預覽" />
  &nbsp;
  <img src="../docs/assets/desktop-daily-sketch.png" width="48%" alt="日記下方無邊框伴生手繪" />
</p>
<p align="center">
  <img src="../docs/assets/desktop-books-library.png" width="48%" alt="內建書架封面格線" />
  &nbsp;
  <img src="../docs/assets/desktop-epub-reader.png" width="48%" alt="純原生 EPUB 3 閱讀器" />
</p>
<p align="center">
  <img src="../docs/assets/ipad-pdf-editor.png" width="28%" alt="iPad Pro 原生 PDF 標註編輯" />
  &nbsp;
  <img src="../docs/assets/preview-notebook-ipad.png" width="28%" alt="iPad Pro 實體分頁手寫筆記本" />
  &nbsp;
  <img src="../docs/assets/iphone-daily-note.png" width="18%" alt="iPhone 17 Pro 每日日記" />
  &nbsp;
  <img src="../docs/assets/iphone-epub-reader.png" width="18%" alt="iPhone 17 Pro EPUB 3 閱讀器" />
</p>

---

## 核心特色

1. **流暢本地 Markdown、每日日記與伴生手繪**
   - 純原生即時預覽（Live Preview），支援標題、Callout、GFM 表格、26+ 程式語言原生語法高亮、雙向連結 `[[path|alias]]` 與重新命名自動更新連結。
   - 支援按年歸檔每日日記（`00_journal/YYYY/YYYY-MM-DD.md`）、範本展開、`‹ YYYY-MM-DD ›` 日期步進器，以及筆記下方無邊框呈現的同名伴生手繪（`*.snb`）。
2. **內建書架與純原生 EPUB 2/3 + PDF 閱讀批註**
   - 依全部、閱讀中、資料夾、作者、格式、語言六大維度整理庫中 EPUB 與 PDF，提供 5 款紙張主題、中西文字體排版、多層目錄、書籤與一鍵引用至日記。
   - 原生 ISO 32000-1 PDF 編輯（螢光標記、便利貼、文字框、Apple Pencil 向量筆跡與頁面管理），零隱藏附檔。
3. **真實實體分頁手寫筆記本（`*.snb/` + `ILP1`）**
   - 模擬真實紙本手帳（`A5`、`B5`、`A4`、`iPad 3:4`；方格、橫線、點陣、空白），拒絕令人迷失的無限畫布。
   - iPad 端事件驅動 Metal 繪圖（靜止 CPU 接近 0%），支援 Apple Pencil 筆刷、套索移動、文字方塊；iPhone 端提供手寫筆記唯讀檢視與匯出。
   - 一鍵匯出**多頁向量 PDF（`.pdf`）**與 **Xournal++（`.xopp`）**。
4. **內建零伺服器跨裝置同步（LAN / Tailscale mTLS 1.3）**
   - 裝置間點對點直連加密（ECDSA P-256 證書 SHA-256 指紋釘紮），無任何中繼或雲端伺服器。
   - 行動裝置掃描桌面端一次性 QR 碼即可完成配對，自動在 App 私有目錄建立同名知識庫從 0 拉取；電腦端預設存放於 `~/silex/<知識庫名>`，支援軟體內無縫遷移庫位置與背景自動同步開關（配對後自動開啟，可手動關閉或由 Nix 宣告式管理）。
   - 內建按庫隔離狀態、示範庫禁同步、`99_trash/` 安全軟刪除、`.ilp`/`.snb` 無損筆跡合併，以及大量刪除防黑洞熔斷保護。

---

## 開放手寫格式規範（歡迎生態系相容互通）

Silex 應用程式免費提供使用（程式碼不開源），但**底層手寫檔案格式（`ILP1` 與 `*.snb/`）以 [CC0 1.0 公眾領域](../LICENSE-SPEC) 完全公開**：

- 完整二進位與 JSON 規範（v1.1）：**[`spec/FORMAT.md`](../spec/FORMAT.md)** 與 JSON Schema **[`spec/notebook.schema.json`](../spec/notebook.schema.json)**
- 單標頭檔純 C99 `ILP1` 頁面編解碼與 CRDT 合併庫（`stb` 風格、零外部相依）：**[`spec/ilp1.h`](../spec/ilp1.h)**（測試：[`spec/ilp1_test.c`](../spec/ilp1_test.c)）
- 單標頭檔純 C99 `*.snb/` 筆記本清單解析與 CRDT 合併庫（`stb` 風格、零外部相依）：**[`spec/snb.h`](../spec/snb.h)**（測試：[`spec/snb_test.c`](../spec/snb_test.c)）
- 零相依 Python 3 命令列參考工具（建立、驗證、合併、SVG / `.xopp` 匯出）：**[`spec/ilp1_tool.py`](../spec/ilp1_tool.py)**

誠摯歡迎其他筆記軟體、手寫應用與轉換工具實作相容，讓手寫筆記永久開放流通。

---

## 下載、Homebrew 與 Nix 二進位安裝

- **無頭 SSH 終端機唯讀瀏覽（`silex -cli`）**：零 X11/Wayland/AppKit 相依，支援類 GUI 滑鼠點擊與左鍵拖曳自動複製（OSC 52 + 本機剪貼簿）、復古方向鍵（`↑↓←→` + `Enter` + `Esc`）、書架資料夾篩選與 EPUB 目錄跳轉、SSH 雙層自適應圖形（Kitty 真像素 + 純 UTF-8 六分塊/點字）及 5 語言內建手冊，詳見 **[`spec/CLI.md`](../spec/CLI.md)**。
- **iPad / iPhone（App Store 雙平台實測 `24.1 MB`）**：透過 **[Apple App Store](https://apps.apple.com/app/silexnib/id6839505185)** 安裝（商店上架名 **SilexNib**，安裝後顯示為 **Silex**；含約 `5.5 MB` 原生主體＋約 `18 MB` 內建可選 Tailscale 遠端同步）
- **Android（`arm64-v8a`，Android 8.0+ / API 26+）**：純原生 Kotlin + OpenGL ES 3.0 + C++20 核心 + 原生 PDFium + 內建 Tailscale，支援 S Pen 手寫、即時預覽 Markdown、Niagara 日記快速索引、書架 EPUB/PDF、畫廊圖層與 QR/區網/Tailscale mTLS 1.3 同步：
  - **Google Play 封閉測試（Beta，約 `20 MB`）**：**1)** 加入公開的 **[Silex Android Testers Google 群組](https://groups.google.com/g/silex-android-testers)** → **2)** 前往 **[Google Play 加入測試並安裝 Silex](https://play.google.com/apps/testing/com.keithxc.silex)**
  - **直接下載正式簽章 APK（`36.6 MB`）**：前往 **[GitHub Releases](https://github.com/keithxc/silexnib/releases/latest)** 取得 `Silex-<ver>-android-arm64.apk`
- **macOS（Apple Silicon，macOS 14+）**：
  - **Homebrew Cask**（自動安裝已簽章公證的 `Silex.app` 與 `silex` / `silex-syncd` 命令列工具）：`brew install --cask keithxc/tap/silex`
  - **直接下載**：前往 **[GitHub Releases](https://github.com/keithxc/silexnib/releases/latest)** 下載已簽章公證的離線獨立包 `.dmg`（`81 MB`）或 `.zip`（`65 MB`）（內建 Qt 6、ICU 與 Tailscale 遠端同步）
- **Windows 10/11（`x86_64` 與 `ARM64`）**：前往 **[GitHub Releases](https://github.com/keithxc/silexnib/releases/latest)** 下載免權限安裝包 `Silex-<ver>-windows-{x86_64,arm64}-setup.exe`（x64 `28 MB` / ARM64 `31 MB`，自動加入 `PATH` 與 `silex://` 協定）或免安裝可攜壓縮包 `Silex-<ver>-windows-{x86_64,arm64}-portable.zip`（x64 `38 MB` / ARM64 `47 MB`），內建 ConPTY `silex -cli`、共享 `tsnetkit.dll` 與 Windows 防火牆一鍵放行
- **Linux（`x86_64` 與 `aarch64` / ARM64）**：前往 **[GitHub Releases](https://github.com/keithxc/silexnib/releases/latest)** 下載各發行版獨立包（發行版套件 x86_64 `62–63 MB` / ARM64 `59–61 MB`，適用 `glibc >= 2.39`，內建 Qt 6、PDFium、ICU 與 Tailscale；通用 AppImage x86_64 `114 MB` / ARM64 `111 MB` 另透過 `sharun` 內建私有 glibc，已實測相容 Ubuntu 22.04+）：
  - **通用單檔 AppImage（全 `x86_64` / `aarch64` 發行版）**：`Silex-<ver>-{x86_64,aarch64}.AppImage`（`114 MB` / `111 MB`，自包含私有 glibc）
  - **Debian / Ubuntu / Mint / Pop!_OS**：`silex_<ver>_{amd64,arm64}.deb`（`63 MB` / `61 MB`）
  - **Fedora / openSUSE / RHEL / Bazzite**：`silex-<ver>.{x86_64,aarch64}.rpm`（`63 MB` / `61 MB`）
  - **Arch / Arch Linux ARM / CachyOS / Manjaro**：`silex-<ver>-{x86_64,aarch64}.pkg.tar.zst`（`62 MB` / `59 MB`）
  - **可攜壓縮包**：`silex-<ver>-linux-{x86_64,aarch64}.tar.gz`（`62 MB` / `59 MB`）
- **NixOS / nix-darwin / Home Manager（預編譯二進位 Flake，支援 `x86_64-linux`、`aarch64-linux`、`aarch64-darwin`）**：`nix run github:keithxc/silexnib`（並提供 `nixosModules.silex`、`darwinModules.silex` 與 `homeManagerModules.silex`）
- **授權與第三方聲明**：閉源免費軟體（[LICENSE](../LICENSE)），第三方開源元件聲明（含動態連結 Qt 6 LGPL-3.0 與 PDFium Apache-2.0/BSD-3-Clause）見 [THIRD_PARTY_LICENSES.md](../THIRD_PARTY_LICENSES.md)
- **隱私權政策**：[https://keithxc.github.io/silexnib/privacy.html](https://keithxc.github.io/silexnib/privacy.html)
- **問題回報與建議**：[GitHub Issues](https://github.com/keithxc/silexnib/issues)
