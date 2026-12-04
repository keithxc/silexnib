/* Silex GitHub Pages — Interactive Controller
 * - Strict 5-language i18n (en, zh-TW, ja, ko, de — never zh-CN)
 * - 2-state OS-reverting color-scheme toggle synchronized across tabs
 * - Accessible WAI-ARIA tablists (with beforematch find-in-page activation)
 * - Native <dialog closedby="any"> Lightbox with Safari/Firefox exit fallbacks
 * - OS-aware download tab selection + one-click clipboard copy
 */
(function () {
  "use strict";

  var SUPPORTED = ["en", "zh-TW", "ja", "ko", "de"];
  var THEME_KEY = "silexnib_theme";
  var LANG_KEY = "silexnib_lang";

  /* ==================== 1. Color Scheme Toggle ==================== */
  var metaScheme = document.querySelector('meta[name="color-scheme"]');
  var darkMQ = window.matchMedia("(prefers-color-scheme: dark)");

  function getStoredTheme() {
    try {
      var v = localStorage.getItem(THEME_KEY);
      return v === "light" || v === "dark" ? v : null;
    } catch (e) {
      return null;
    }
  }

  function applyTheme(stored) {
    if (!metaScheme) return;
    metaScheme.content = stored || "light dark";
  }

  function toggleTheme() {
    var stored = getStoredTheme();
    var sys = darkMQ.matches ? "dark" : "light";
    var rendered = stored || sys;
    var target = rendered === "dark" ? "light" : "dark";
    if (target === sys) {
      try { localStorage.removeItem(THEME_KEY); } catch (e) {}
      applyTheme(null);
    } else {
      try { localStorage.setItem(THEME_KEY, target); } catch (e) {}
      applyTheme(target);
    }
  }

  var themeBtn = document.getElementById("themeToggle");
  if (themeBtn) {
    themeBtn.addEventListener("click", toggleTheme);
  }
  window.addEventListener("storage", function (e) {
    if (e.key === THEME_KEY) applyTheme(getStoredTheme());
  });

  /* ==================== 2. 5-Language i18n ==================== */
  var I18N = {
    en: {
      "nav.features": "Features",
      "nav.cli": "Terminal CLI",
      "nav.performance": "Performance",
      "nav.sync": "Sync",
      "nav.format": "Open Format",
      "nav.download": "Download",
      "nav.privacy": "Privacy",
      "nav.support": "Support",
      "nav.menu": "Menu",
      "nav.closeMenu": "Close menu",
      "nav.home": "Overview",
      "media.zoom": "Zoom",
      "hero.badge": "Pure Native C++20 & Metal · Zero Electron · Free Forever",
      "hero.title": "Notes, Books & Handwriting — Pure Native, Zero Cloud.",
      "hero.lead": "Silex unites fast Live Preview Markdown, year-archived Daily Notes, a pure-native EPUB 2/3 & PDF library, physical Apple Pencil & S Pen notebooks, headless SSH CLI, and zero-server mTLS 1.3 sync across macOS, Linux, Windows, Android, iPad, and iPhone.",
      "hero.ctaDownload": "Download Silex",
      "hero.ctaAndroidBeta": "Android Beta (Google Play)",
      "hero.ctaFormat": "Open ILP1 / .snb Format",
      "hero.ctaGithub": "GitHub",
      "m1.label": "Lower RAM vs Electron",
      "m1.sub": "203 MB GUI · 178 MB BG vs 1,039 MB",
      "m2.label": "Quick Switcher",
      "m2.sub": "Fuzzy match on 2,383-file vault (M4)",
      "m3.label": "6-Device QuickPush",
      "m3.sub": "Direct LAN / Tailscale mTLS 1.3 mesh",
      "m4.label": "iPad & iPhone App",
      "m4.sub": "3.8 MB on App Store · Desktop core 5.8–7.5 MB (+Qt 6/PDFium libs in offline pkgs)",
      "feat.kicker": "Built for Real Workflows",
      "feat.title": "Four Native Pillars, One Clean Local Vault.",
      "feat.lead": "Every Markdown note, attachment bundle, EPUB book, annotated PDF, and physical handwriting notebook stays an ordinary file you own forever.",
      "tab.daily": "Daily Notes & Markdown",
      "tab.books": "Books & PDF Reader",
      "tab.ink": "Apple Pencil & .snb",
      "tab.sync": "mTLS 1.3 Sync",
      "f1.title": "Daily Notes with Borderless Companion Sketches",
      "f1.desc": "Write in crisp pure-native Live Preview with GFM tables, callouts, wikilinks, and Tasks Rollup — and sketch freely right below your journal in a sibling .snb notebook.",
      "f1.b1": "Hardcoded 00_journal/YYYY/YYYY-MM-DD.md with optional template expansion & single-click calendar stepping",
      "f1.b2": "Portable ./<note>.assets/ bundles automatically follow renames & moves with zero broken links",
      "f1.b3": "Sibling <note>.snb sketches render borderlessly below Markdown on macOS, Linux, Windows, Android, iPad & iPhone",
      "f1.b4": "Native syntax highlighting for 26+ programming languages & instant 2.76 ms full-text search",
      "f2.title": "Instant Offline Bookshelf & ISO 32000-1 PDF Editor",
      "f2.desc": "A zero-WebView EPUB 2/3 engine in C++20 + TextKit 2 / Qt opens books in 0.31 ms alongside first-class native PDF annotations saved directly inside the standard PDF.",
      "f2.b1": "Browse by All, Reading, Folders, Authors, Format, or Language with 2-tier cover caching (41.7 ms for 592 books)",
      "f2.b2": "5 warm & Soft Dark paper themes, Latin + CJK font stacks, collapsible multi-level TOC & #fragment bookmarks",
      "f2.b3": "One-click Quote-to-Note inserts formatted citations straight into today's Daily Note",
      "f2.b4": "PDF highlights, sticky notes, FreeText, Apple Pencil vector /Ink & page organizer — zero sidecars",
      "f3.title": "Physical Page-by-Page Notebooks, Never an Infinite Void",
      "f3.desc": "Fixed A5, B5, A4, and iPad 3:4 paper presets driven by a triple-buffered Metal ink engine (~0% idle CPU) on iPad and full mouse/keyboard parity on Desktop.",
      "f3.b1": "Fountain pen, gel pen, brush, highlighter, lasso move, text blocks & discrete per-page ILP1 storage",
      "f3.b2": "iPhone opens handwritten notebooks safely in view-only mode (zoom, flip, export) — zero pocket edits",
      "f3.b3": "One-click export to multi-page vector PDF (.pdf) and Xournal++ (.xopp)",
      "f3.b4": "Open CC0 1.0 Public Domain binary format (ilp1.h, snb.h, Python CLI) for lifelong portability",
      "f4.title": "Direct LAN & Tailscale Sync — Zero Servers, Zero Accounts",
      "f4.desc": "Pair macOS, Linux, Windows, Android, iPad, and iPhone by scanning a one-time QR code with SHA-256 certificate pinning. Changes propagate across your private mesh in under 400 ms.",
      "f4.b1": "Mutual TLS 1.3 (TLS_AES_256_GCM_SHA384) directly between your own devices — never touches a cloud relay",
      "f4.b2": "Monotonic CRDT merging for .ilp pages and notebook.json prevents overwrites on concurrent Apple Pencil edits",
      "f4.b3": "100% pure vaults with zero .silex/ hidden directories — safe for Git, rsync, or Syncthing",
      "f4.b4": "Black-hole circuit breaker automatically halts sync if an unmounted volume drops >80% of files",
      "qs.kicker": "New in v1.0.3 · Zero-Friction Setup & Windows",
      "qs.title": "Guided First-Run, Illustrated Demo & Native Windows 10/11.",
      "qs.lead": "Start cleanly from any local folder, explore the built-in illustrated User Guide, manage every vault & sync setting in one unified sidebar, and pair macOS, Linux, Windows, iPad & iPhone with one click on LAN.",
      "qs.cap1": "First-Run Welcome Onboarding · Custom default folder & Close Current Vault",
      "qs.cap2": "Built-In Illustrated Demo Guide (00_User_Guide.md) with embedded diagrams",
      "qs.cap3": "Unified Sidebar Settings · All vault & sync controls in one calm place",
      "qs.cap4": "Nearby LAN Click-to-Pair & Receive QR across macOS, Linux, Windows & iOS",
      "qs.c1Tag": "Onboarding & Demo Vault",
      "qs.c1Title": "Zero-Guesswork First Launch",
      "qs.c1Desc": "Pick an existing folder, create a vault anywhere with live full-path preview, pull from another device, or open the illustrated Demo Vault — and return anytime via Close Current Vault in Settings.",
      "qs.c2Tag": "Windows 10/11 · x86_64",
      "qs.c2Title": "Full Native Windows & ConPTY CLI",
      "qs.c2Desc": "Ships as a zero-UAC per-user NSIS installer (21 MB) and self-contained Portable ZIP (28 MB) with PDFium, ConPTY silex -cli, UTF-8 NTFS safety, and automatic one-click Windows Defender Firewall allow.",
      "qs.c3Tag": "LAN Discovery · 1 Click",
      "qs.c3Title": "Effortless Multi-PC Pairing",
      "qs.c3Desc": "Nearby Mac, Linux, and Windows machines appear automatically inside Sync & Devices — click once to fill IP:Port or double-click to initiate SHA-256 verified mTLS 1.3 pairing (plus full Nix slug vaultId support).",
      "cli.kicker": "Headless SSH Mode · Zero GUI Dependency",
      "cli.title": "Browse Your Entire Vault Right Inside the Terminal.",
      "cli.lead": "Run silex -cli locally or over SSH with zero X11, Wayland, or AppKit dependency. Operate it like a GUI with mouse clicks and drag-to-copy (OSC 52) or a retro D-Pad (↑↓←→ + Enter + Esc), with SSH-probed two-layer graphics, Books folders & EPUB TOC, and a 5-language Manual.",
      "cli.cap1": "Layer 1 · Pure-UTF-8 Sextant 2×3 two-color mosaic (--graphics sextant)",
      "cli.cap2": "Layer 2 · Kitty Graphics native pixels (auto-probed over SSH)",
      "cli.cap3": "Handwritten .snb notebook · 2×4 Shaded Braille + Auto-Crop",
      "cli.cap4": "Built-in 5-language Manual (--manual / F1 / M) with heading folding",
      "cli.c1Tag": "GUI Mouse + Retro D-Pad",
      "cli.c1Title": "Drag-to-Copy & Books TOC",
      "cli.c1Desc": "Click buttons, tabs (×), Books folders & EPUB TOC directly or steer with ↑↓←→ + Enter + Esc. Drag-select any text to auto-copy via OSC 52 (even over SSH/tmux) + local clipboard, and quit cleanly via [×] or q.",
      "cli.c2Tag": "SSH Auto-Probe · 7 Modes",
      "cli.c2Title": "Two-Layer Adaptive Graphics",
      "cli.c2Desc": "1-RTT SSH probes auto-select Kitty native pixels, 2×3 Sextant, 2×2 Quadrant, or 2×4 Braille (pure UTF-8 in tmux). Override anytime via --graphics or press m live, backed by DEC 2026 synced frames & 8-slot PNG caching.",
      "cli.c3Tag": "Strictly Read-Only · 0 Writes",
      "cli.c3Title": "Built-In Manual & Folding",
      "cli.c3Desc": "Never writes vault files, QSettings, or sync state and never binds port 48995. Includes a 5-language built-in Manual with auto-folded chapters and heading folding (z / Z / J / K / click) on every note.",
      "cli.readDoc": "Read Full CLI.md Guide",
      "perf.kicker": "Measured, Not Claimed",
      "perf.title": "5.1× Less Memory. Sub-Millisecond Navigation.",
      "perf.lead": "Benchmarked side-by-side on the exact same 2,383-file / 1.88 GB local vault (1,134 Markdown notes, 480 EPUBs, 112 PDFs, 394 images, 3 .snb notebooks).",
      "perf.caption": "Real 2,383-file / 1.88 GB Vault · AMD Ryzen 7 7840U (NixOS KDE Wayland) & Apple M4 (macOS)",
      "plat.kicker": "One Shared C++20 Core",
      "plat.title": "Native on Every Screen You Own",
      "plat.lead": "Zero cross-platform web wrappers. Every platform renders with its native UI toolkit while sharing one verified C++20 engine.",
      "spec.kicker": "Open Standard · CC0 1.0 Public Domain",
      "spec.title": "Your Handwriting Is Never Locked In.",
      "spec.lead": "While Silex's compiled binaries are freeware, the ILP1 page format and *.snb/ notebook container are dedicated to the Public Domain with single-header C99 SDKs and a zero-dependency Python CLI.",
      "dl.kicker": "100% Free Forever · Zero Accounts",
      "dl.title": "Download Silex",
      "dl.lead": "Pick your platform below. Releases ship Homebrew Cask & signed Apple Silicon macOS packages, 6 Linux formats, native Windows 10/11 installers, Android Google Play Closed Testing & signed APK, a zero-compile Nix Flake, and the universal iPad & iPhone app.",
      "dl.tabMac": "macOS",
      "dl.tabLinux": "Linux",
      "dl.tabWin": "Windows",
      "dl.tabNix": "Nix / NixOS",
      "dl.tabAndroid": "Android",
      "dl.tabIos": "iPad & iPhone",
      "dl.releasesBtn": "Browse All GitHub Releases",
      "dl.copy": "Copy",
      "dl.copied": "Copied",
      "footer.copy": "© 2026 Silex · Pure Native, Offline-First, Free Forever."
    },
    "zh-TW": {
      "nav.features": "核心功能",
      "nav.cli": "終端機 CLI",
      "nav.performance": "效能實測",
      "nav.sync": "零伺服器同步",
      "nav.format": "開放格式",
      "nav.download": "立即下載",
      "nav.privacy": "隱私權",
      "nav.support": "支援與 FAQ",
      "nav.menu": "選單",
      "nav.closeMenu": "關閉選單",
      "nav.home": "首頁總覽",
      "media.zoom": "放大檢視",
      "hero.badge": "純原生 C++20 與 Metal · 零 Electron · 永久免費",
      "hero.title": "本地筆記、書籍閱讀與實體手寫 — 純原生，無雲端。",
      "hero.lead": "Silex 整合高速即時預覽 Markdown、按年歸檔每日日記、純原生 EPUB 2/3 與 PDF 書架、Apple Pencil 與 S Pen 實體分頁手寫筆記本、無頭 SSH 終端機檢視，以及涵蓋 macOS、Linux、Windows、Android、iPad 與 iPhone 的零伺服器 mTLS 1.3 跨裝置同步。",
      "hero.ctaDownload": "下載 Silex",
      "hero.ctaAndroidBeta": "Android 測試版（Google Play）",
      "hero.ctaFormat": "開放手寫規範（ILP1 / .snb）",
      "hero.ctaGithub": "GitHub",
      "m1.label": "記憶體更低（對比 Electron）",
      "m1.sub": "桌面 GUI 203 MB · 背景 178 MB vs 1,039 MB",
      "m2.label": "快速檔案切換",
      "m2.sub": "2,383 檔真實知識庫模糊檢索（M4）",
      "m3.label": "六裝置即時推送",
      "m3.sub": "區網 / Tailscale 直連 mTLS 1.3 網狀同步",
      "m4.label": "iPad & iPhone 實測體積",
      "m4.sub": "App Store 實裝 3.8 MB · 桌面主體 5.8–7.5 MB（跨版獨立包另含 Qt 6 / PDFium）",
      "feat.kicker": "為真實知識工作而生",
      "feat.title": "四大純原生核心，一座純淨本地知識庫。",
      "feat.lead": "所有 Markdown 筆記、單篇附件資料夾、EPUB 電子書、批註 PDF 與實體手寫筆記本皆為標準本機檔案，資料永遠屬於你。",
      "tab.daily": "每日日記與 Markdown",
      "tab.books": "書架與 EPUB / PDF",
      "tab.ink": "Apple Pencil 手寫本",
      "tab.sync": "mTLS 1.3 同步",
      "f1.title": "每日日記與無邊框伴生手繪",
      "f1.desc": "以純原生即時預覽流暢書寫 GFM 表格、Callout、雙向連結與待辦彙總，並在日記下方直接檢視同名 .snb 手寫草圖。",
      "f1.b1": "標準 00_journal/YYYY/YYYY-MM-DD.md 按年歸檔，支援範本展開與單鍵日期步進",
      "f1.b2": "可攜式 ./<筆記名>.assets/ 附件資料夾隨更名與搬移自動同步更新連結",
      "f1.b3": "同名 <筆記名>.snb 草圖於 macOS、Linux、Windows、Android、iPad、iPhone 筆記正文下方無邊框呈現",
      "f1.b4": "原生支援 26+ 種程式語言語法高亮與 2.76 ms 全庫全文搜尋",
      "f2.title": "離線書架與標準 ISO 32000-1 PDF 編輯器",
      "f2.desc": "零 WebView 的 C++20 + TextKit 2 / Qt 原生 EPUB 2/3 引擎僅需 0.31 ms 開書，並提供零隱藏附檔的原生 PDF 標註與頁面整理。",
      "f2.b1": "依全部、閱讀中、資料夾、作者、格式、語言六維瀏覽，兩層封面快取（592 本書 41.7 ms 開啟）",
      "f2.b2": "5 款溫潤紙張與柔暗主題、中西文字體堆疊、多層目錄、#fragment 錨點書籤",
      "f2.b3": "一鍵「引用至筆記」直接將摘錄與出處寫入當日日記",
      "f2.b4": "螢光標記、便利貼、文字框、Apple Pencil 向量筆跡與頁面整理直接寫入標準 PDF",
      "f3.title": "真實紙本分頁手寫本，拒絕迷失的無限畫布",
      "f3.desc": "固定 A5、B5、A4 與 iPad 3:4 紙張規格，iPad 採三重緩衝 Metal 筆跡引擎（靜止 CPU 接近 0%），桌面端亦可直接檢視與編輯。",
      "f3.b1": "鋼筆、中性筆、筆刷、螢光筆、套索移動、文字方塊，每頁獨立儲存為 ILP1 二進位檔",
      "f3.b2": "iPhone 端嚴格唯讀檢視（縮放、翻頁、匯出），杜絕口袋誤觸破壞筆跡",
      "f3.b3": "一鍵匯出多頁向量 PDF（.pdf）與 Xournal++（.xopp）",
      "f3.b4": "以 CC0 1.0 公眾領域完全公開 ILP1 / *.snb/ 格式，附單標頭 C99 函式庫與 Python 工具",
      "f4.title": "區網與 Tailscale 直連同步 — 零伺服器、零帳號",
      "f4.desc": "掃描一次性 QR 碼並核對 SHA-256 證書指紋即可串聯 macOS、Linux、Windows、Android、iPad 與 iPhone，多裝置筆跡與筆記 400 ms 內即時收斂。",
      "f4.b1": "裝置間以雙向 mTLS 1.3（TLS_AES_256_GCM_SHA384）點對點直連，絕不經過任何雲端中繼",
      "f4.b2": ".ilp 與 notebook.json 採單調 CRDT 無損合併，多裝置同時手寫絕不覆蓋遺失",
      "f4.b3": "知識庫目錄 100% 純淨無 .silex/ 隱藏設定檔，可放心搭配 Git、rsync 或 Syncthing",
      "f4.b4": "內建大量刪除防黑洞熔斷保護，硬碟未掛載或誤清超過 80% 檔案時自動暫停同步",
      "qs.kicker": "v1.0.3 全新登場 · 初次引導與原生 Windows",
      "qs.title": "初次啟動引導、圖文示範手冊與原生 Windows 10/11。",
      "qs.lead": "從本機任一資料夾輕鬆開始、閱讀內建圖文操作說明、於統一左側設定集中管理知識庫與同步，並在區網點擊一次即可完成 macOS、Linux、Windows、iPad 與 iPhone 跨端配對。",
      "qs.cap1": "初次啟動歡迎引導 · 自訂預設儲存路徑與隨時關閉目前知識庫",
      "qs.cap2": "內建示範庫圖文操作手冊（00_User_Guide.md）與內嵌架構示意圖",
      "qs.cap3": "統一左側設定面板 · 集中管理知識庫、同步裝置與五語言切換",
      "qs.cap4": "區網裝置一點即填、雙擊發起配對，全面支援 macOS、Linux、Windows 與 iOS",
      "qs.c1Tag": "新手引導與示範庫",
      "qs.c1Title": "零門檻初次上手體驗",
      "qs.c1Desc": "開啟既有資料夾、自訂路徑建立新知識庫（即時預覽完整路徑）、從其他裝置同步或先體驗內建圖文示範庫；隨時可透過「關閉目前知識庫」回到引導頁。",
      "qs.c2Tag": "Windows 10/11 · x86_64",
      "qs.c2Title": "完整原生 Windows 與 ConPTY CLI",
      "qs.c2Desc": "提供免管理員權限 NSIS 安裝包（21 MB）與免安裝可攜壓縮包（28 MB），內建 PDFium、ConPTY 唯讀終端機檢視、UTF-8 路徑保護與 Windows 防火牆一鍵放行。",
      "qs.c3Tag": "區網自動發現 · 雙擊配對",
      "qs.c3Title": "跨電腦零輸入快速串聯",
      "qs.c3Desc": "同區網的 Mac、Linux 與 Windows 裝置自動列於同步對話框中，點一下自動填入地址、點兩下直接發起 SHA-256 校驗配對（亦完整相容 Nix 宣告式 vaultId）。",
      "cli.kicker": "無頭 SSH 終端機模式 · 零圖形視窗依賴",
      "cli.title": "直接在終端機裡像 GUI 一樣流暢瀏覽知識庫。",
      "cli.lead": "無需 X11、Wayland 或 AppKit，於本機或 SSH 執行 silex -cli 即可嚴格唯讀瀏覽所有筆記、書籍、PDF 與手寫本；支援類 GUI 滑鼠點擊與左鍵拖曳自動複製（OSC 52）、復古方向鍵操作（↑↓←→ + Enter + Esc）、書架資料夾篩選與 EPUB 目錄跳轉，以及 SSH 雙層圖形與 5 語言操作手冊。",
      "cli.cap1": "第 1 層 · 純 UTF-8 六分塊 2×3 雙色馬賽克（--graphics sextant）",
      "cli.cap2": "第 2 層 · Kitty Graphics 原生真像素（SSH 自動探測啟用）",
      "cli.cap3": "手寫 .snb 筆記本 · 2×4 灰階點字 + 筆跡自動裁切",
      "cli.cap4": "內建 5 語言唯讀操作手冊（--manual / F1 / M）與標題自動摺疊",
      "cli.c1Tag": "類 GUI 滑鼠 + 方向鍵操控",
      "cli.c1Title": "拖曳選取複製與書架目錄",
      "cli.c1Desc": "直接滑鼠點擊分頁（×）、按鈕、書架資料夾與 EPUB 專屬目錄，或以 ↑↓←→ + Enter + Esc 復古操控。文件區左鍵拖曳選字即自動經 OSC 52（支援 SSH/tmux）與系統剪貼簿複製，點 [×] 或按 q 即可退出。",
      "cli.c2Tag": "SSH 自動探測 · 7 檔圖形",
      "cli.c2Title": "雙層自適應終端圖形引擎",
      "cli.c2Desc": "1 RTT 帶內探測穿透 SSH 自動切換 Kitty 真像素、2×3 六分塊、2×2 四分塊或 2×4 點字（tmux 內維持純 UTF-8）。可隨時以 --graphics 或 m 鍵切換，搭配 DEC 2026 同步幀與 8 槽 PNG 快取零殘影。",
      "cli.c3Tag": "嚴格唯讀 · 0 磁碟寫入",
      "cli.c3Title": "內建操作手冊與標題摺疊",
      "cli.c3Desc": "絕不寫入知識庫檔案、QSettings 或同步狀態，也不監聽 48995 連接埠。內建 5 語言唯讀操作手冊（預設自動摺疊各章節），且所有 Markdown 筆記皆支援 z / Z / J / K 與滑鼠點擊標題摺疊。",
      "cli.readDoc": "閱讀完整 CLI.md 操作文件",
      "perf.kicker": "真實知識庫實測",
      "perf.title": "記憶體低 5.1 倍，毫秒級回應。",
      "perf.lead": "於同一份 2,383 個檔案 / 1.88 GB 本地知識庫（1,134 篇 Markdown、480 本 EPUB、112 份 PDF、394 張圖片、3 本 .snb 手寫本）實測對比。",
      "perf.caption": "真實 2,383 檔 / 1.88 GB 知識庫 · AMD Ryzen 7 7840U（NixOS Wayland）與 Apple M4（macOS）",
      "plat.kicker": "共享純 C++20 核心",
      "plat.title": "每一塊螢幕都是 100% 原生體驗",
      "plat.lead": "絕不使用跨平台網頁外殼。各系統皆採用原生介面框架，底層共用同一套經過完整測試的 C++20 核心。",
      "spec.kicker": "開放標準 · CC0 1.0 公眾領域",
      "spec.title": "您的手寫筆記永不被綁定。",
      "spec.lead": "Silex 執行檔永久免費提供，底層 ILP1 頁面格式與 *.snb/ 筆記本規範更以 CC0 1.0 完全公開，附帶零相依 C99 單標頭 SDK 與 Python CLI，歡迎所有筆記軟體互通相容。",
      "dl.kicker": "永久免費 · 無需帳號",
      "dl.title": "下載 Silex",
      "dl.lead": "選擇您的平台。提供 macOS Homebrew Cask 與 Apple Silicon 公證套件、6 種 Linux 原生格式、原生 Windows 10/11 安裝包、Android Google Play 封閉測試與簽章 APK、免編譯 Nix Flake 與 iPad / iPhone 通用版（App Store 上架名 SilexNib）。",
      "dl.tabMac": "macOS",
      "dl.tabLinux": "Linux",
      "dl.tabWin": "Windows",
      "dl.tabNix": "Nix / NixOS",
      "dl.tabAndroid": "Android",
      "dl.tabIos": "iPad 與 iPhone",
      "dl.releasesBtn": "前往 GitHub Releases 查看全部版本",
      "dl.copy": "複製",
      "dl.copied": "已複製",
      "footer.copy": "© 2026 Silex · 純原生、離線優先、永久免費。"
    },
    ja: {
      "nav.features": "機能",
      "nav.cli": "端末 CLI",
      "nav.performance": "性能測定",
      "nav.sync": "同期",
      "nav.format": "オープン仕様",
      "nav.download": "ダウンロード",
      "nav.privacy": "プライバシー",
      "nav.support": "サポート",
      "nav.menu": "メニュー",
      "nav.closeMenu": "メニューを閉じる",
      "nav.home": "概要",
      "media.zoom": "拡大",
      "hero.badge": "ピュアネイティブ C++20 & Metal · Zero Electron · 完全無料",
      "hero.title": "ノート・電子書籍・手書きを、クラウドなしの純ネイティブで。",
      "hero.lead": "Silex は高速ライブプレビュー Markdown、年別デイリーノート、ネイティブ EPUB 2/3 & PDF リーダー、Apple Pencil & S Pen ページ手書きノート、ヘッドレス SSH CLI、サーバー不要の mTLS 1.3 同期を macOS・Linux・Windows・Android・iPad・iPhone で統合します。",
      "hero.ctaDownload": "Silex をダウンロード",
      "hero.ctaAndroidBeta": "Android ベータ（Google Play）",
      "hero.ctaFormat": "オープン仕様 (ILP1 / .snb)",
      "hero.ctaGithub": "GitHub",
      "m1.label": "Electron 比でメモリ削減",
      "m1.sub": "GUI 203 MB・常駐 178 MB vs 1,039 MB",
      "m2.label": "クイックスイッチャー",
      "m2.sub": "2,383 ファイル保管庫で即座に検索 (M4)",
      "m3.label": "6 端末クイック同期",
      "m3.sub": "LAN / Tailscale 直接 mTLS 1.3 メッシュ",
      "m4.label": "iPad & iPhone アプリ容量",
      "m4.sub": "App Store 3.8 MB · デスクトップ本体 5.8–7.5 MB（単体配布版は Qt 6 / PDFium 同梱）",
      "feat.kicker": "実務のための設計",
      "feat.title": "4 つのネイティブ体験、1 つの純粋なローカル保管庫。",
      "feat.lead": "すべての Markdown、添付フォルダ、EPUB、注釈付き PDF、手書きノートは標準ファイルのまま手元に保存されます。",
      "tab.daily": "デイリーノート",
      "tab.books": "本棚 & EPUB/PDF",
      "tab.ink": "手書きノート",
      "tab.sync": "mTLS 1.3 同期",
      "f1.title": "デイリーノートとシームレスな手書きスケッチ",
      "f1.desc": "GFM テーブル、コールアウト、Wiki リンクを備えた純ネイティブ Markdown の直下に、同名 .snb スケッチを枠なしで表示します。",
      "f1.b1": "00_journal/YYYY/YYYY-MM-DD.md 自動整理、テンプレート展開・日付ステッパー対応",
      "f1.b2": "./<note>.assets/ が名前変更や移動に自動追従しリンク切れを防止",
      "f1.b3": "同名 .snb スケッチを macOS / Linux / Windows / Android / iPad / iPhone 全機種でノート直下に表示",
      "f1.b4": "26 言語以上の構文ハイライトと 2.76 ms の全文検索",
      "f2.title": "WebView 不使用の本棚 & ISO 32000-1 PDF 編集",
      "f2.desc": "C++20 + TextKit 2 / Qt 製 EPUB 2/3 エンジンは 0.31 ms で書籍を開き、標準 PDF へ直接保存する本格注釈機能を備えます。",
      "f2.b1": "6 軸フィルターと 2 層表紙キャッシュ（592 冊の書棚を 41.7 ms で表示）",
      "f2.b2": "5 種の紙テーマ（Soft Dark 含む）、多階層目次、#fragment ブックマーク",
      "f2.b3": "ワンクリック「Quote-to-Note」で引用を今日のデイリーノートへ記録",
      "f2.b4": "ハイライト、付箋、テキスト、Apple Pencil ベクターインクをサイドカーなしで保存",
      "f3.title": "無限キャンバスではなく、本物のページ単位ノート",
      "f3.desc": "固定用紙（A5 / B5 / A4 / iPad 3:4）とトリプルバッファ Metal インク（待機時 CPU 約 0%）で紙のような書き心地を実現。",
      "f3.b1": "万年筆・ゲルペン・ブラシ・蛍光ペン・投げ縄・テキスト、ページ別 ILP1 保存",
      "f3.b2": "iPhone は安全な閲覧専用モード（ズーム・ページ送り・書き出し）で誤操作を防止",
      "f3.b3": "複数ページベクター PDF（.pdf）と Xournal++（.xopp）へワンクリック出力",
      "f3.b4": "CC0 1.0 パブリックドメイン仕様（ilp1.h / snb.h / Python CLI）を公開",
      "f4.title": "LAN / Tailscale 直接同期 — サーバーもアカウントも不要",
      "f4.desc": "ワンタイム QR コードと SHA-256 証明書ピンニングでペアリング。変更は 400 ms 未満で全端末へ反映されます。",
      "f4.b1": "相互認証 TLS 1.3 で端末間を直接暗号化通信、クラウド中継は一切なし",
      "f4.b2": ".ilp / notebook.json の単調 CRDT マージで複数端末の同時手書きも無損失統合",
      "f4.b3": "保管庫内に .silex/ 隠し設定を作らず、Git や rsync とも完全に調和",
      "f4.b4": "80% 超のファイル消失を検知して同期を自動停止するブラックホール保護",
      "qs.kicker": "v1.0.3 の新機能 · 初回ガイド & ネイティブ Windows",
      "qs.title": "迷わない初回案内・図解デモ＆ネイティブ Windows 10/11。",
      "qs.lead": "任意のローカルフォルダからすぐ開始でき、内蔵の図解ガイドや統合サイドバー設定を備え、LAN 上の macOS・Linux・Windows・iPad・iPhone をクリックひとつでペアリングできます。",
      "qs.cap1": "初回ウェルカム画面 · 保存先カスタマイズ＆「現在の保管庫を閉じる」",
      "qs.cap2": "内蔵デモ保管庫の図解ガイド（00_User_Guide.md）と埋め込み構成図",
      "qs.cap3": "統合サイドバー設定 · 保管庫・同期・5 言語切替を 1 か所に集約",
      "qs.cap4": "LAN 自動検出でクリック入力・ダブルクリック接続（macOS / Linux / Windows / iOS）",
      "qs.c1Tag": "初回ガイド & デモ",
      "qs.c1Title": "直感的なセットアップ体験",
      "qs.c1Desc": "既存フォルダを開く、保存先を選んで新規作成、別端末から同期、図解付きデモ保管庫の試用まで 1 画面で完結。設定の「現在の保管庫を閉じる」でいつでも戻れます。",
      "qs.c2Tag": "Windows 10/11 · x86_64",
      "qs.c2Title": "完全ネイティブ Windows & ConPTY CLI",
      "qs.c2Desc": "管理者権限不要の NSIS インストーラ（21 MB）とポータブル ZIP（28 MB）を提供。PDFium・ConPTY silex -cli・Windows ファイアウォールワンクリック許可に対応。",
      "qs.c3Tag": "LAN 自動検出 · ワンクリック",
      "qs.c3Title": "PC 間ペアリングをさらに手軽に",
      "qs.c3Desc": "同一 LAN 上の Mac・Linux・Windows 端末を自動表示。1 回クリックでアドレス入力、ダブルクリックで SHA-256 検証付き mTLS 1.3 ペアリングを開始できます。",
      "cli.kicker": "ヘッドレス SSH モード · GUI 不要",
      "cli.title": "端末の中から GUI 感覚で保管庫全体を閲覧。",
      "cli.lead": "X11・Wayland・AppKit なしでローカル端末や SSH 上から silex -cli を起動。マウスクリック＆ドラッグ自動コピー（OSC 52）や十字キー操作（↑↓←→ + Enter + Esc）、本棚フォルダ選択＆EPUB 目次、SSH 2 層グラフィックと 5 言語マニュアルを備えます。",
      "cli.cap1": "第 1 層 · 純 UTF-8 2×3 Sextant 2 色モザイク (--graphics sextant)",
      "cli.cap2": "第 2 層 · Kitty Graphics ネイティブ画素 (SSH 自動判定)",
      "cli.cap3": "手書き .snb ノート · 2×4 シェード点字 + 自動トリミング",
      "cli.cap4": "5 言語内蔵マニュアル (--manual / F1 / M) と見出し折りたたみ",
      "cli.c1Tag": "GUI マウス + 十字キー操作",
      "cli.c1Title": "ドラッグコピー＆本棚・目次",
      "cli.c1Desc": "タブ（×）・ボタン・本棚フォルダ・EPUB 目次を直接クリック、または ↑↓←→ + Enter + Esc で操作可能。本文ドラッグ選択で OSC 52（SSH/tmux 経由可）＆ローカルクリップボードへ自動コピー、[×] または q で終了。",
      "cli.c2Tag": "SSH 自動プローブ · 7 モード",
      "cli.c2Title": "2 層適応グラフィック描画",
      "cli.c2Desc": "1 RTT の SSH 透過判定で Kitty 真画素・2×3 Sextant・2×2 Quadrant・2×4 点字を自動選択（tmux は純 UTF-8）。--graphics や m キーで随時切替、DEC 2026 同期フレームと 8 スロット PNG キャッシュ対応。",
      "cli.c3Tag": "完全読み取り専用 · 書込 0",
      "cli.c3Title": "内蔵マニュアルと見出し折りたたみ",
      "cli.c3Desc": "Vault・QSettings・同期設定には一切書き込まずポート 48995 も開きません。自動折りたたみ対応の 5 言語内蔵マニュアルと、全 Markdown ノートで使える見出し折りたたみ（z / Z / J / K / クリック）を搭載。",
      "cli.readDoc": "CLI.md 詳細ガイドを読む",
      "perf.kicker": "実測ベンチマーク",
      "perf.title": "メモリ消費 5.1 分の 1、サブミリ秒の応答。",
      "perf.lead": "同一の 2,383 ファイル / 1.88 GB 実保管庫で Obsidian 1.13.7（Electron 43）と直接比較計測。",
      "perf.caption": "2,383 ファイル / 1.88 GB 実保管庫 · AMD Ryzen 7 7840U (NixOS) & Apple M4 (macOS)",
      "plat.kicker": "共通 C++20 コア",
      "plat.title": "すべての端末で妥協のないネイティブ体験",
      "plat.lead": "Web ラッパーは一切不使用。共通 C++20 エンジンの上で各 OS 固有のツールキットが動作します。",
      "spec.kicker": "オープン規格 · CC0 1.0",
      "spec.title": "手書きデータを永遠にロックインしない。",
      "spec.lead": "ILP1 ページ形式と *.snb/ コンテナは CC0 1.0 で完全公開。単一ヘッダ C99 SDK と Python CLI を同梱しています。",
      "dl.kicker": "完全無料 · アカウント不要",
      "dl.title": "Silex をダウンロード",
      "dl.lead": "お使いのプラットフォームを選択してください。macOS（Homebrew Cask / DMG / ZIP）、6 種の Linux パッケージ、Windows 10/11、Android（Google Play クローズドテスト / APK）、Nix Flake、App Store（掲載名：SilexNib）をサポート。",
      "dl.tabMac": "macOS",
      "dl.tabLinux": "Linux",
      "dl.tabWin": "Windows",
      "dl.tabNix": "Nix / NixOS",
      "dl.tabAndroid": "Android",
      "dl.tabIos": "iPad & iPhone",
      "dl.releasesBtn": "GitHub Releases ですべての版を見る",
      "dl.copy": "コピー",
      "dl.copied": "コピー済み",
      "footer.copy": "© 2026 Silex · ピュアネイティブ・オフライン優先・完全無料。"
    },
    ko: {
      "nav.features": "주요 기능",
      "nav.cli": "터미널 CLI",
      "nav.performance": "성능 벤치마크",
      "nav.sync": "동기화",
      "nav.format": "오픈 규격",
      "nav.download": "다운로드",
      "nav.privacy": "개인정보",
      "nav.support": "지원",
      "nav.menu": "메뉴",
      "nav.closeMenu": "메뉴 닫기",
      "nav.home": "개요",
      "media.zoom": "확대",
      "hero.badge": "순수 네이티브 C++20 & Metal · Zero Electron · 평생 무료",
      "hero.title": "노트, 전자책, 필기를 클라우드 없는 순수 네이티브로.",
      "hero.lead": "Silex는 빠른 라이브 프리뷰 Markdown, 연도별 데일리 노트, 네이티브 EPUB 2/3 & PDF 서재, 페이지 단위 Apple Pencil & S Pen 필기 노트, 헤드리스 SSH CLI, 서버 없는 mTLS 1.3 동기화를 macOS·Linux·Windows·Android·iPad·iPhone에 통합했습니다.",
      "hero.ctaDownload": "Silex 다운로드",
      "hero.ctaAndroidBeta": "Android 베타 (Google Play)",
      "hero.ctaFormat": "오픈 규격 (ILP1 / .snb)",
      "hero.ctaGithub": "GitHub",
      "m1.label": "Electron 대비 낮은 메모리",
      "m1.sub": "GUI 203 MB · 백그라운드 178 MB vs 1,039 MB",
      "m2.label": "빠른 전환기",
      "m2.sub": "2,383개 파일 보관함 즉시 검색 (M4)",
      "m3.label": "6대 기기 즉시 동기화",
      "m3.sub": "LAN / Tailscale 직접 mTLS 1.3 메시",
      "m4.label": "iPad & iPhone 앱 크기",
      "m4.sub": "App Store 3.8 MB · 데스크톱 본체 5.8–7.5 MB (독립 패키지는 Qt 6·PDFium 포함)",
      "feat.kicker": "실전 워크플로 설계",
      "feat.title": "네 가지 순수 네이티브 핵심, 하나의 깨끗한 로컬 보관함.",
      "feat.lead": "모든 Markdown 노트, 첨부 번들, EPUB, 주석 PDF, 필기 노트가 일반 로컬 파일로 영구 보존됩니다.",
      "tab.daily": "데일리 노트 & Markdown",
      "tab.books": "서재 & EPUB/PDF",
      "tab.ink": "Apple Pencil 필기",
      "tab.sync": "mTLS 1.3 동기화",
      "f1.title": "데일리 노트와 경계 없는 동반 스케치",
      "f1.desc": "GFM 표, 콜아웃, 위키링크를 네이티브로 편집하면서 노트 바로 아래에 동반 .snb 스케치를 자연스럽게 표시합니다.",
      "f1.b1": "00_journal/YYYY/YYYY-MM-DD.md 자동 정리, 템플릿 전개 및 원클릭 날짜 이동",
      "f1.b2": "휴대용 ./<note>.assets/ 번들이 파일 이름 변경·이동 시 링크를 자동 갱신",
      "f1.b3": "동반 .snb 스케치를 macOS·Linux·Windows·Android·iPad·iPhone 전 기기에서 Markdown 아래에 표시",
      "f1.b4": "26개 이상 언어 구문 강조와 2.76 ms 전체 전문 검색",
      "f2.title": "WebView 없는 오프라인 서재 & ISO 32000-1 PDF 편집",
      "f2.desc": "C++20 + TextKit 2 / Qt 네이티브 EPUB 2/3 엔진으로 0.31 ms 만에 책을 열고, 사이드카 없이 표준 PDF 주석을 저장합니다.",
      "f2.b1": "6가지 차원 필터와 2단 표지 캐시(592권 서재 41.7 ms 로드)",
      "f2.b2": "5가지 종이 테마(Soft Dark 포함), 다단계 목차, #fragment 북마크",
      "f2.b3": "원클릭 Quote-to-Note로 책 인용구를 오늘의 데일리 노트에 바로 기록",
      "f2.b4": "형광펜, 스티커 메모, 텍스트, Apple Pencil 벡터 잉크와 페이지 구성",
      "f3.title": "무한 캔버스가 아닌 실제 종이 페이지 필기 노트",
      "f3.desc": "고정 용지(A5·B5·A4·iPad 3:4)와 트리플 버퍼 Metal 엔진(유휴 CPU 약 0%)으로 iPad와 데스크톱에서 일관된 필기를 제공합니다.",
      "f3.b1": "만년필·젤펜·브러시·형광펜·올가미·텍스트 및 페이지별 ILP1 바이너리 저장",
      "f3.b2": "iPhone에서는 안전한 읽기 전용 모드(확대·페이지 넘김·내보내기)로 오작동 방지",
      "f3.b3": "다중 페이지 벡터 PDF(.pdf) 및 Xournal++(.xopp) 원클릭 내보내기",
      "f3.b4": "CC0 1.0 퍼블릭 도메인 규격(ilp1.h, snb.h, Python CLI) 완전 공개",
      "f4.title": "LAN / Tailscale 직접 동기화 — 서버 없음, 계정 없음",
      "f4.desc": "일회용 QR 코드와 SHA-256 인증서 피닝으로 페어링하면 400 ms 이내에 모든 기기가 동기화됩니다.",
      "f4.b1": "상호 TLS 1.3으로 내 기기 간 직접 암호화 통신 — 클라우드 중계 없음",
      "f4.b2": ".ilp 및 notebook.json 단조 CRDT 병합으로 동시 필기 충돌 무손실 해결",
      "f4.b3": "보관함 폴더에 숨김 .silex/ 설정 파일 생성 없음 — Git/rsync 완전 호환",
      "f4.b4": "80% 이상 파일 유실 감지 시 동기화를 자동 차단하는 블랙홀 보호 회로",
      "qs.kicker": "v1.0.3 신규 · 첫 실행 온보딩 & 네이티브 Windows",
      "qs.title": "직관적인 첫 실행 안내, 일러스트 데모 & 네이티브 Windows 10/11.",
      "qs.lead": "원하는 로컬 폴더에서 즉시 시작하고 내장 일러스트 가이드를 탐색하며, 통합 사이드바 설정과 LAN 원클릭 페어링으로 macOS·Linux·Windows·iPad·iPhone을 손쉽게 연결하세요.",
      "qs.cap1": "첫 실행 환영 화면 · 기본 저장 위치 설정 및 현재 보관함 닫기",
      "qs.cap2": "내장 데모 보관함 일러스트 사용자 가이드(00_User_Guide.md)",
      "qs.cap3": "통합 사이드바 설정 · 보관함·동기화·5개 언어 전환을 한곳에",
      "qs.cap4": "LAN 기기 클릭 주소 자동 입력 & 더블클릭 즉시 페어링",
      "qs.c1Tag": "온보딩 & 데모 보관함",
      "qs.c1Title": "망설임 없는 첫 설정",
      "qs.c1Desc": "기존 폴더 열기, 원하는 경로에 새 보관함 생성, 다른 기기에서 동기화, 일러스트 데모 체험을 한 화면에서 제공하며 설정의 '현재 보관함 닫기'로 언제든 돌아올 수 있습니다.",
      "qs.c2Tag": "Windows 10/11 · x86_64",
      "qs.c2Title": "네이티브 Windows & ConPTY CLI",
      "qs.c2Desc": "UAC 불필요 사용자 설치 파일(21 MB)과 포터블 ZIP(28 MB)을 제공하며 PDFium, ConPTY silex -cli, Windows 방화벽 원클릭 허용을 내장했습니다.",
      "qs.c3Tag": "LAN 자동 검색 · 원클릭",
      "qs.c3Title": "간편한 멀티 PC 페어링",
      "qs.c3Desc": "같은 LAN의 Mac·Linux·Windows 기기가 자동으로 표시됩니다. 한 번 클릭하면 주소가 채워지고 더블클릭하면 SHA-256 검증 mTLS 1.3 페어링을 바로 시작합니다.",
      "cli.kicker": "헤드리스 SSH 모드 · GUI 불필요",
      "cli.title": "터미널 안에서도 GUI처럼 보관함 전체를 열람하세요.",
      "cli.lead": "X11·Wayland·AppKit 없이 로컬이나 SSH에서 silex -cli를 실행하세요. 마우스 클릭·드래그 자동 복사(OSC 52)와 방향키(↑↓←→ + Enter + Esc) 조작, 서재 폴더 선택·EPUB 목차, SSH 2계층 그래픽 및 5개 언어 매뉴얼을 지원합니다.",
      "cli.cap1": "1계층 · 순수 UTF-8 2×3 Sextant 2색 모자이크 (--graphics sextant)",
      "cli.cap2": "2계층 · Kitty Graphics 네이티브 픽셀 (SSH 자동 감지)",
      "cli.cap3": "필기 .snb 노트 · 2×4 음영 점자 + 자동 크롭",
      "cli.cap4": "5개 언어 내장 설명서 (--manual / F1 / M) 및 제목 접기",
      "cli.c1Tag": "GUI 마우스 + 방향키 조작",
      "cli.c1Title": "드래그 복사 및 서재 폴더·목차",
      "cli.c1Desc": "탭(×)·버튼·서재 폴더·EPUB 목차를 직접 클릭하거나 ↑↓←→ + Enter + Esc로 탐색합니다. 문서에서 드래그 선택 시 OSC 52(SSH/tmux 지원) 및 로컬 클립보드에 자동 복사되며 [×] 또는 q로 종료합니다.",
      "cli.c2Tag": "SSH 자동 프로브 · 7가지 모드",
      "cli.c2Title": "2계층 적응형 그래픽 렌더링",
      "cli.c2Desc": "1-RTT SSH 프로브로 Kitty 네이티브, 2×3 Sextant, 2×2 Quadrant, 2×4 점자를 자동 선택합니다(tmux는 순수 UTF-8). --graphics 또는 m 키로 즉시 전환하며 DEC 2026 동기화 프레임과 8슬롯 PNG 캐시를 지원합니다.",
      "cli.c3Tag": "엄격한 읽기 전용 · 쓰기 0",
      "cli.c3Title": "내장 매뉴얼 및 제목 접기",
      "cli.c3Desc": "보관함 파일·QSettings·동기화 상태를 절대 수정하지 않으며 포트 48995도 열지 않습니다. 장이 자동 접히는 5개 언어 내장 설명서와 모든 마크다운 노트의 제목 접기(z / Z / J / K / 클릭)를 제공합니다.",
      "cli.readDoc": "전체 CLI.md 가이드 읽기",
      "perf.kicker": "실측 성능 데이터",
      "perf.title": "5.1배 적은 메모리, 1밀리초 미만의 응답.",
      "perf.lead": "동일한 2,383개 파일 / 1.88 GB 실제 로컬 보관함에서 Obsidian 1.13.7(Electron 43)과 직접 비교했습니다.",
      "perf.caption": "실제 2,383파일 / 1.88 GB 보관함 · AMD Ryzen 7 7840U (NixOS) & Apple M4 (macOS)",
      "plat.kicker": "공유 순수 C++20 코어",
      "plat.title": "모든 기기에서 타협 없는 네이티브 경험",
      "plat.lead": "웹 래퍼 없이 단일 C++20 코어 위에서 각 OS 고유의 네이티브 UI 툴킷으로 구동됩니다.",
      "spec.kicker": "오픈 표준 · CC0 1.0 퍼블릭 도메인",
      "spec.title": "당신의 필기 데이터는 절대 종속되지 않습니다.",
      "spec.lead": "ILP1 페이지 규격과 *.snb/ 컨테이너는 단일 헤더 C99 SDK 및 Python CLI와 함께 CC0 1.0으로 공개되어 있습니다.",
      "dl.kicker": "평생 무료 · 계정 불필요",
      "dl.title": "Silex 다운로드",
      "dl.lead": "플랫폼을 선택하세요. Apple Silicon macOS(Homebrew Cask / DMG / ZIP), 6종 Linux 네이티브 패키지, Windows 10/11, Android(Google Play 비공개 테스트 / APK), Nix Flake 및 App Store(등록명: SilexNib)를 지원합니다.",
      "dl.tabMac": "macOS",
      "dl.tabLinux": "Linux",
      "dl.tabWin": "Windows",
      "dl.tabNix": "Nix / NixOS",
      "dl.tabAndroid": "Android",
      "dl.tabIos": "iPad & iPhone",
      "dl.releasesBtn": "GitHub Releases 전체 보기",
      "dl.copy": "복사",
      "dl.copied": "복사됨",
      "footer.copy": "© 2026 Silex · 순수 네이티브, 오프라인 우선, 평생 무료."
    },
    de: {
      "nav.features": "Funktionen",
      "nav.cli": "Terminal-CLI",
      "nav.performance": "Benchmarks",
      "nav.sync": "Sync",
      "nav.format": "Offenes Format",
      "nav.download": "Download",
      "nav.privacy": "Datenschutz",
      "nav.support": "Support",
      "nav.menu": "Menü",
      "nav.closeMenu": "Menü schließen",
      "nav.home": "Übersicht",
      "media.zoom": "Zoom",
      "hero.badge": "100 % Nativ C++20 & Metal · Ohne Electron · Dauerhaft Gratis",
      "hero.title": "Notizen, Bücher & Handschrift — Nativ, ohne Cloud.",
      "hero.lead": "Silex vereint blitzschnelles Live-Preview-Markdown, jahresarchivierte Tagesnotizen, eine native EPUB-2/3- & PDF-Bibliothek, seitenbasierte Apple-Pencil- & S-Pen-Notizbücher, Headless-SSH-CLI und serverlose mTLS-1.3-Synchronisierung für macOS, Linux, Windows, Android, iPad und iPhone.",
      "hero.ctaDownload": "Silex herunterladen",
      "hero.ctaAndroidBeta": "Android-Beta (Google Play)",
      "hero.ctaFormat": "Offenes ILP1 / .snb Format",
      "hero.ctaGithub": "GitHub",
      "m1.label": "Weniger RAM als Electron",
      "m1.sub": "203 MB GUI · 178 MB BG vs. 1.039 MB",
      "m2.label": "Quick Switcher",
      "m2.sub": "Fuzzy-Suche über 2.383 Dateien (M4)",
      "m3.label": "6-Geräte-QuickPush",
      "m3.sub": "Direktes LAN / Tailscale mTLS-1.3-Mesh",
      "m4.label": "iPad & iPhone App-Größe",
      "m4.sub": "3,8 MB im App Store · Desktop-Kern 5,8–7,5 MB (+Qt 6 / PDFium in Offline-Paketen)",
      "feat.kicker": "Für echte Arbeitsabläufe",
      "feat.title": "Vier native Säulen, ein sauberer lokaler Tresor.",
      "feat.lead": "Jede Markdown-Notiz, jedes Anhangspaket, jedes EPUB, jedes annotierte PDF und jedes Notizbuch bleibt eine gewöhnliche Datei auf Ihrem Datenträger.",
      "tab.daily": "Tagesnotizen & Markdown",
      "tab.books": "Bücher & PDF-Editor",
      "tab.ink": "Apple Pencil & .snb",
      "tab.sync": "mTLS-1.3-Sync",
      "f1.title": "Tagesnotizen mit rahmenlosen Begleit-Skizzen",
      "f1.desc": "Schreiben Sie flüssig in nativem Live-Preview-Markdown mit Tabellen, Callouts und Aufgaben — und sehen Sie zugehörige .snb-Skizzen direkt darunter.",
      "f1.b1": "Jahresstruktur 00_journal/YYYY/YYYY-MM-DD.md mit Vorlagen & Kalender-Stepper",
      "f1.b2": "Portable ./<note>.assets/-Ordner aktualisieren Links beim Umbenennen automatisch",
      "f1.b3": "Zugehörige .snb-Skizzen erscheinen unter Markdown auf macOS, Linux, Windows, Android, iPad & iPhone",
      "f1.b4": "Syntax-Highlighting für 26+ Sprachen & 2,76 ms Volltextsuche",
      "f2.title": "Offline-Bücherregal & nativer ISO-32000-1-PDF-Editor",
      "f2.desc": "Eine C++20-EPUB-Engine ohne WebView öffnet Bücher in 0,31 ms; PDF-Anmerkungen werden ohne Sidecars direkt im Standard-PDF gespeichert.",
      "f2.b1": "6 Ansichtsdimensionen & zweistufiger Cover-Cache (41,7 ms für 592 Bücher)",
      "f2.b2": "5 Papier-Themes inkl. Soft Dark, Typografie-Regler, mehrstufiges Inhaltsverzeichnis & Lesezeichen",
      "f2.b3": "Ein-Klick Quote-to-Note übernimmt Zitate direkt in die heutige Tagesnotiz",
      "f2.b4": "Markierungen, Haftnotizen, Freitext, Apple-Pencil-Vektortinte & Seitenverwaltung",
      "f3.title": "Echte Papierseiten statt endloser Leinwand",
      "f3.desc": "Feste Formate (A5, B5, A4, iPad 3:4), dreifach gepufferte Metal-Engine (~0 % Leerlauf-CPU) am iPad und volle Desktop-Bearbeitung.",
      "f3.b1": "Füller, Gelstift, Pinsel, Textmarker, Lasso, Textblöcke & diskrete ILP1-Seitendateien",
      "f3.b2": "Auf dem iPhone sicher im reinen Ansichtsmodus (Zoom, Blättern, Export) ohne Fehleingaben",
      "f3.b3": "Ein-Klick-Export als mehrseitiges Vektor-PDF (.pdf) und Xournal++ (.xopp)",
      "f3.b4": "CC0-1.0-Public-Domain-Format (ilp1.h, snb.h, Python-CLI) für dauerhafte Offenheit",
      "f4.title": "Direkte LAN- & Tailscale-Synchronisierung ohne Server",
      "f4.desc": "Koppeln Sie macOS, Linux, Windows, Android, iPad und iPhone per Einmal-QR-Code mit SHA-256-Pinning — Änderungen konvergieren in unter 400 ms.",
      "f4.b1": "Gegenseitiges TLS 1.3 direkt zwischen Ihren Geräten — kein Cloud-Relay",
      "f4.b2": "Monotoner CRDT-Merge für .ilp & notebook.json schützt parallele Handschrift-Striche",
      "f4.b3": "100 % saubere Tresore ohne versteckte .silex/-Ordner — ideal für Git & rsync",
      "f4.b4": "Schutzschalter stoppt Sync automatisch, falls >80 % der Dateien plötzlich fehlen",
      "qs.kicker": "Neu in v1.0.3 · Erststart-Assistent & Windows",
      "qs.title": "Geführter Erststart, illustrierte Demo & natives Windows 10/11.",
      "qs.lead": "Starten Sie sauber aus jedem lokalen Ordner, entdecken Sie die illustrierte Kurzanleitung, verwalten Sie Tresore und Sync zentral in der Seitenleiste und koppeln Sie Geräte per Klick im LAN.",
      "qs.cap1": "Willkommens-Onboarding · Eigener Standardordner & Tresor schließen",
      "qs.cap2": "Illustrierte Demo-Anleitung (00_User_Guide.md) mit eingebetteten Diagrammen",
      "qs.cap3": "Einheitliche Seitenleisten-Einstellungen · Tresore, Sync & 5 Sprachen",
      "qs.cap4": "LAN-Geräte per Klick übernehmen oder per Doppelklick direkt koppeln",
      "qs.c1Tag": "Onboarding & Demo-Tresor",
      "qs.c1Title": "Klarer Start ohne Umwege",
      "qs.c1Desc": "Bestehenden Ordner öffnen, neuen Tresor mit Pfadvorschau anlegen, von anderem Gerät synchronisieren oder die illustrierte Demo erkunden — jederzeit rückkehrbar über „Aktuellen Tresor schließen“.",
      "qs.c2Tag": "Windows 10/11 · x86_64",
      "qs.c2Title": "Natives Windows & ConPTY-CLI",
      "qs.c2Desc": "Verfügbar als Benutzer-Installer ohne Admin-Zwang (21 MB) und Portable-ZIP (28 MB) mit PDFium, ConPTY-CLI (silex -cli) und Ein-Klick-Freigabe für die Windows-Firewall.",
      "qs.c3Tag": "LAN-Erkennung · 1 Klick",
      "qs.c3Title": "Mühelose Multi-PC-Kopplung",
      "qs.c3Desc": "Nahegelegene Mac-, Linux- und Windows-Rechner erscheinen automatisch im LAN — einmal klicken füllt IP:Port, Doppelklick startet die SHA-256-verifizierte mTLS-1.3-Kopplung.",
      "cli.kicker": "Headless-SSH-Modus · Ohne GUI",
      "cli.title": "Bedienen Sie Ihren Tresor im Terminal wie eine GUI.",
      "cli.lead": "Starten Sie silex -cli lokal oder über SSH ganz ohne X11, Wayland oder AppKit. Steuerung per Mausklick & Drag-to-Copy (OSC 52) oder Retro-Steuerkreuz (↑↓←→ + Enter + Esc), mit Bücher-Ordnerauswahl, EPUB-Inhaltsverzeichnis, SSH-Zweischicht-Grafik und 5-Sprachen-Handbuch.",
      "cli.cap1": "Ebene 1 · Reines UTF-8 Sextant 2×3 Zweifarben-Mosaik (--graphics sextant)",
      "cli.cap2": "Ebene 2 · Kitty Graphics Native Pixel (über SSH automatisch erkannt)",
      "cli.cap3": "Handschrift-Notizbuch .snb · 2×4 Schattiertes Braille + Auto-Crop",
      "cli.cap4": "Eingebautes 5-Sprachen-Handbuch (--manual / F1 / M) mit Faltung",
      "cli.c1Tag": "GUI-Maus + Retro-Steuerkreuz",
      "cli.c1Title": "Drag-to-Copy & Bücher-TOC",
      "cli.c1Desc": "Klicken Sie Tabs (×), Buttons, Bücher-Ordner & EPUB-TOC direkt an oder navigieren Sie per ↑↓←→ + Enter + Esc. Text markieren kopiert automatisch per OSC 52 (auch über SSH/tmux) + Zwischenablage; beenden mit [×] oder q.",
      "cli.c2Tag": "SSH-Erkennung · 7 Modi",
      "cli.c2Title": "Zweischicht-Grafik-Engine",
      "cli.c2Desc": "1-RTT-SSH-Abfragen wählen automatisch Kitty Native, 2×3 Sextant, 2×2 Quadrant oder 2×4 Braille (in tmux rein UTF-8). Per --graphics oder Taste m umschaltbar, mit DEC-2026-Sync-Frames & 8-Slot-PNG-Cache.",
      "cli.c3Tag": "Strikt Schreibgeschützt · 0 Writes",
      "cli.c3Title": "Eingebautes Handbuch & Faltung",
      "cli.c3Desc": "Ändert niemals Tresor-Dateien, QSettings oder Sync-Daten und öffnet nie Port 48995. Enthält ein 5-sprachiges Handbuch mit automatisch eingeklappten Kapiteln sowie Überschriften-Faltung (z / Z / J / K / Klick).",
      "cli.readDoc": "Vollständige CLI.md lesen",
      "perf.kicker": "Gemessen statt versprochen",
      "perf.title": "5,1× weniger Speicher. Sub-Millisekunden-Tempo.",
      "perf.lead": "Direkt verglichen auf demselben 2.383-Dateien / 1,88-GB-Tresor gegen Obsidian 1.13.7 (Electron 43).",
      "perf.caption": "Realer 2.383-Dateien / 1,88-GB-Tresor · AMD Ryzen 7 7840U (NixOS) & Apple M4 (macOS)",
      "plat.kicker": "Ein gemeinsamer C++20-Kern",
      "plat.title": "Nativ auf jedem Ihrer Bildschirme",
      "plat.lead": "Keine Web-Wrapper. Jede Plattform nutzt ihr natives UI-Toolkit über derselben C++20-Engine.",
      "spec.kicker": "Offener Standard · CC0 1.0 Public Domain",
      "spec.title": "Ihre Handschrift bleibt für immer frei.",
      "spec.lead": "Das ILP1-Seitenformat und *.snb/-Notizbücher sind gemeinfrei (CC0 1.0) inklusive Single-Header-C99-SDKs und Python-CLI.",
      "dl.kicker": "Dauerhaft Gratis · Ohne Konto",
      "dl.title": "Silex herunterladen",
      "dl.lead": "Wählen Sie Ihre Plattform: Apple-Silicon-macOS (Homebrew Cask / DMG / ZIP), 6 Linux-Paketformate, Windows 10/11, Android (Google Play Beta / APK), Nix Flake und App Store (Eintrag: SilexNib).",
      "dl.tabMac": "macOS",
      "dl.tabLinux": "Linux",
      "dl.tabWin": "Windows",
      "dl.tabNix": "Nix / NixOS",
      "dl.tabAndroid": "Android",
      "dl.tabIos": "iPad & iPhone",
      "dl.releasesBtn": "Alle GitHub Releases ansehen",
      "dl.copy": "Kopieren",
      "dl.copied": "Kopiert",
      "footer.copy": "© 2026 Silex · 100 % Nativ, Offline-First, Dauerhaft Gratis."
    }
  };

  function pickLocale(tag) {
    if (!tag) return "en";
    var low = tag.toLowerCase();
    if (low.indexOf("zh-tw") === 0 || low.indexOf("zh-hant") === 0 || low.indexOf("zh-hk") === 0) return "zh-TW";
    if (low.indexOf("ja") === 0) return "ja";
    if (low.indexOf("ko") === 0) return "ko";
    if (low.indexOf("de") === 0) return "de";
    return "en";
  }

  function applyLang(lang) {
    if (SUPPORTED.indexOf(lang) < 0) lang = "en";
    document.documentElement.lang = lang;
    var dict = I18N[lang] || I18N.en;
    var nodes = document.querySelectorAll("[data-i18n]");
    for (var i = 0; i < nodes.length; i++) {
      var key = nodes[i].getAttribute("data-i18n");
      if (dict[key]) nodes[i].textContent = dict[key];
    }
    var ariaNodes = document.querySelectorAll("[data-i18n-aria]");
    for (var j = 0; j < ariaNodes.length; j++) {
      var ariaKey = ariaNodes[j].getAttribute("data-i18n-aria");
      if (dict[ariaKey]) ariaNodes[j].setAttribute("aria-label", dict[ariaKey]);
    }
    var picker = document.getElementById("langPicker");
    if (picker && picker.value !== lang) picker.value = lang;
  }

  var savedLang = null;
  try { savedLang = localStorage.getItem(LANG_KEY); } catch (e) {}
  applyLang(SUPPORTED.indexOf(savedLang) >= 0 ? savedLang : pickLocale(navigator.language));

  var langPicker = document.getElementById("langPicker");
  if (langPicker) {
    langPicker.addEventListener("change", function () {
      applyLang(langPicker.value);
      try { localStorage.setItem(LANG_KEY, langPicker.value); } catch (e) {}
    });
  }

  /* ==================== 3. Accessible Tabs (with beforematch, scroll-into-view & fade fallback) ==================== */
  function initTablistFadeFallback(tablist) {
    var supportsScrollTimeline = !!(window.CSS && window.CSS.supports && window.CSS.supports("animation-timeline", "scroll()"));
    if (supportsScrollTimeline || !("IntersectionObserver" in window)) return;
    var first = tablist.firstElementChild;
    var last = tablist.lastElementChild;
    if (!first || !last) return;
    var obs = new IntersectionObserver(function (entries) {
      entries.forEach(function (entry) {
        if (entry.target === first) {
          tablist.classList.toggle("more-start", entry.intersectionRatio < 1);
        }
        if (entry.target === last) {
          tablist.classList.toggle("more-end", entry.intersectionRatio < 1);
        }
      });
    }, { root: tablist, threshold: 1, rootMargin: "1px" });
    obs.observe(first);
    obs.observe(last);
  }

  function initTabGroup(root) {
    var tablist = root.querySelector('[role="tablist"], [focusgroup*="tablist"]');
    if (!tablist) return;
    if (!tablist.hasAttribute("role")) tablist.setAttribute("role", "tablist");
    initTablistFadeFallback(tablist);
    var tabs = Array.prototype.slice.call(tablist.querySelectorAll("button[data-panel]"));
    var panels = tabs.map(function (t) { return document.getElementById(t.getAttribute("data-panel")); });

    function revealTabInList(tab, allowScrollIntoView) {
      if (allowScrollIntoView) {
        try {
          tab.scrollIntoView({ block: "nearest", inline: "nearest", container: "nearest" });
          return;
        } catch (e) {}
      }
      // Safe horizontal-only scroll inside the tablist so initial auto-selection never scrolls the page vertically
      var listRect = tablist.getBoundingClientRect();
      var tabRect = tab.getBoundingClientRect();
      var pad = 28;
      if (tabRect.left < listRect.left + pad) {
        tablist.scrollLeft -= (listRect.left + pad - tabRect.left);
      } else if (tabRect.right > listRect.right - pad) {
        tablist.scrollLeft += (tabRect.right - listRect.right + pad);
      }
    }

    function selectIndex(idx, shouldFocus, shouldScroll) {
      if (idx < 0 || idx >= tabs.length) return;
      tabs.forEach(function (tab, i) {
        var active = i === idx;
        tab.setAttribute("role", "tab");
        tab.setAttribute("aria-selected", active ? "true" : "false");
        tab.tabIndex = active ? 0 : -1;
        tab.toggleAttribute("focusgroupstart", active);
        var panel = panels[i];
        if (panel) {
          if (active) {
            panel.removeAttribute("hidden");
            panel.tabIndex = 0;
          } else {
            panel.setAttribute("hidden", "until-found");
            panel.removeAttribute("tabindex");
          }
        }
      });
      if (shouldFocus) {
        tabs[idx].focus();
      }
      revealTabInList(tabs[idx], !!shouldScroll);
    }

    tabs.forEach(function (tab, idx) {
      tab.addEventListener("click", function () { selectIndex(idx, false, true); });
      tab.addEventListener("keydown", function (e) {
        var next = -1;
        if (e.key === "ArrowRight") next = (idx + 1) % tabs.length;
        else if (e.key === "ArrowLeft") next = (idx - 1 + tabs.length) % tabs.length;
        else if (e.key === "Home") next = 0;
        else if (e.key === "End") next = tabs.length - 1;
        if (next >= 0) {
          e.preventDefault();
          selectIndex(next, true, true);
        }
      });
      var panel = panels[idx];
      if (panel) {
        panel.addEventListener("beforematch", function () { selectIndex(idx, false, true); });
      }
    });

    return { selectById: function (panelId) {
      var idx = tabs.findIndex(function (t) { return t.getAttribute("data-panel") === panelId; });
      if (idx >= 0) selectIndex(idx, false, false);
    }};
  }

  var tabControllers = {};
  document.querySelectorAll("[data-tabs]").forEach(function (el) {
    tabControllers[el.getAttribute("data-tabs")] = initTabGroup(el);
  });

  // Auto-select visitor's platform tab (or explicit #dl-* hash) in the Download Hub
  if (tabControllers.downloads) {
    function selectDownloadFromHash() {
      var h = (window.location.hash || "").replace(/^#/, "");
      if (/^dl-(mac|linux|win|nix|android|ios)$/.test(h)) {
        tabControllers.downloads.selectById(h);
        var dlSec = document.getElementById("download");
        if (dlSec) dlSec.scrollIntoView({ behavior: "smooth", block: "start" });
        return true;
      }
      return false;
    }
    window.addEventListener("hashchange", selectDownloadFromHash);
    if (!selectDownloadFromHash()) {
      var ua = navigator.userAgent || "";
      var plat = (navigator.platform || "").toLowerCase();
      if (/iphone|ipad|ipod/i.test(ua) || (plat === "macintel" && navigator.maxTouchPoints > 1)) {
        tabControllers.downloads.selectById("dl-ios");
      } else if (/android/i.test(ua)) {
        tabControllers.downloads.selectById("dl-android");
      } else if (/win/i.test(plat) || /windows/i.test(ua)) {
        tabControllers.downloads.selectById("dl-win");
      } else if (/linux/i.test(plat) || /linux/i.test(ua)) {
        tabControllers.downloads.selectById("dl-linux");
      } else {
        tabControllers.downloads.selectById("dl-mac");
      }
    }
  }

  /* ==================== 4. One-Click Command Copy ==================== */
  document.querySelectorAll("[data-copy]").forEach(function (btn) {
    btn.addEventListener("click", function () {
      var text = btn.getAttribute("data-copy");
      if (!text || !navigator.clipboard) return;
      navigator.clipboard.writeText(text).then(function () {
        var lang = document.documentElement.lang || "en";
        var dict = I18N[lang] || I18N.en;
        btn.textContent = dict["dl.copied"] || "Copied";
        setTimeout(function () {
          btn.textContent = dict["dl.copy"] || "Copy";
        }, 1600);
      }).catch(function () {});
    });
  });

  /* ==================== 5. Native <dialog> Lightbox (Top-Layer Animated + Fallbacks) ==================== */
  var lightbox = document.getElementById("lightbox");
  var lbImg = document.getElementById("lightboxImg");
  var lbCap = document.getElementById("lightboxCaption");
  var lbClose = document.getElementById("lightboxClose");

  if (lightbox && lbImg && lbCap) {
    var supportsDisplayTransition;
    function canTransitionDisplay() {
      if (supportsDisplayTransition !== undefined) return supportsDisplayTransition;
      if (!window.CSS || !window.CSS.supports || !window.CSS.supports("transition-behavior", "allow-discrete") || !document.body) {
        return false;
      }
      var probe = document.createElement("div");
      probe.style.cssText = "transition: display 1s allow-discrete !important; display: block;";
      document.body.appendChild(probe);
      getComputedStyle(probe).display;
      probe.style.display = "none";
      supportsDisplayTransition = getComputedStyle(probe).display === "block";
      probe.remove();
      return supportsDisplayTransition;
    }

    function supportsTopLayerExit() {
      return !!(window.CSS && window.CSS.supports && window.CSS.supports("overlay", "auto") && canTransitionDisplay());
    }

    function closeLightbox() {
      if (!lightbox.open) return;
      if (!supportsTopLayerExit()) {
        lightbox.setAttribute("data-closing", "");
        var anims = lightbox.getAnimations ? lightbox.getAnimations({ subtree: true }) : [];
        if (anims.length > 0) {
          Promise.race([
            Promise.allSettled(anims.map(function (a) { return a.finished; })),
            new Promise(function (r) { setTimeout(r, 600); })
          ]).then(function () {
            if (!lightbox.hasAttribute("data-closing")) return;
            lightbox.removeAttribute("data-closing");
            if (lightbox.open) lightbox.close();
          });
          return;
        }
        lightbox.removeAttribute("data-closing");
      }
      lightbox.close();
    }

    // Route Esc / closedby cancel through closeLightbox so exit animates cleanly
    lightbox.addEventListener("cancel", function (e) {
      e.preventDefault();
      closeLightbox();
    });

    // Mandatory fallback for browsers without <dialog closedby="any"> support (e.g. Safari)
    if (!("closedBy" in HTMLDialogElement.prototype)) {
      lightbox.addEventListener("click", function (e) {
        if (e.target !== lightbox) return;
        var rect = lightbox.getBoundingClientRect();
        var inside = rect.top <= e.clientY && e.clientY <= rect.top + rect.height &&
                     rect.left <= e.clientX && e.clientX <= rect.left + rect.width;
        if (!inside) closeLightbox();
      });
    }

    if (lbClose) lbClose.addEventListener("click", closeLightbox);

    document.querySelectorAll("button.media-trigger").forEach(function (trigger) {
      trigger.addEventListener("click", function () {
        var img = trigger.querySelector("img");
        if (!img) return;
        lbImg.src = img.currentSrc || img.src;
        lbImg.alt = img.alt || "";
        lbCap.textContent = trigger.getAttribute("data-caption") || img.alt || "Silex";
        lightbox.removeAttribute("data-closing");
        lightbox.showModal();
      });
    });
  }

  /* ==================== 6. Mobile Navigation Drawer (<dialog> + Scroll Snap) ==================== */
  var navDrawer = document.getElementById("navDrawer");
  var menuToggle = document.getElementById("menuToggle");
  var navDrawerClose = document.getElementById("navDrawerClose");

  if (navDrawer && menuToggle) {
    var drawerScroller = navDrawer.querySelector(".nav-drawer-scroller");
    var drawerSheet = navDrawer.querySelector(".nav-drawer-sheet");
    var supportsDrawerScrollTimeline = !!(window.CSS && window.CSS.supports && window.CSS.supports("animation-timeline", "scroll()"));
    var supportsScrollInitialTarget = !!(window.CSS && window.CSS.supports && window.CSS.supports("scroll-initial-target", "nearest"));
    var hasSeenVisible = false;
    var closeFallbackTimer = null;

    function finishCloseDrawer() {
      if (closeFallbackTimer) {
        clearTimeout(closeFallbackTimer);
        closeFallbackTimer = null;
      }
      hasSeenVisible = false;
      if (navDrawer.open) navDrawer.close();
      menuToggle.setAttribute("aria-expanded", "false");
      if (!supportsDrawerScrollTimeline) {
        navDrawer.style.setProperty("--drawer-backdrop", "0");
      }
    }

    function openDrawer() {
      if (!drawerScroller || !drawerSheet || navDrawer.open) return;
      if (closeFallbackTimer) {
        clearTimeout(closeFallbackTimer);
        closeFallbackTimer = null;
      }
      hasSeenVisible = false;
      navDrawer.showModal();
      menuToggle.setAttribute("aria-expanded", "true");

      if (!supportsScrollInitialTarget || drawerScroller.scrollLeft > 1) {
        drawerScroller.scrollTo({ left: 0, behavior: "instant" });
        requestAnimationFrame(function () {
          requestAnimationFrame(function () {
            if (!navDrawer.open) return;
            drawerScroller.scrollTo({ left: drawerSheet.offsetWidth, behavior: "auto" });
          });
        });
      } else {
        drawerScroller.scrollTo({ left: drawerSheet.offsetWidth, behavior: "auto" });
      }
    }

    function closeDrawer(immediate) {
      if (!navDrawer.open) return;
      if (immediate || !drawerScroller || window.matchMedia("(prefers-reduced-motion: reduce)").matches) {
        if (drawerScroller) drawerScroller.scrollTo({ left: 0, behavior: "instant" });
        finishCloseDrawer();
        return;
      }
      drawerScroller.scrollTo({ left: 0, behavior: "auto" });
      if (closeFallbackTimer) clearTimeout(closeFallbackTimer);
      closeFallbackTimer = setTimeout(finishCloseDrawer, 420);
    }

    if (drawerScroller && drawerSheet && "IntersectionObserver" in window) {
      var visibleThreshold = 1 / Math.max(window.innerWidth || 390, 320);
      var drawerObserver = new IntersectionObserver(function (entries) {
        var entry = entries[entries.length - 1];
        if (!entry || !navDrawer.open) return;
        if (entry.intersectionRatio >= visibleThreshold) {
          hasSeenVisible = true;
        }
        if (entry.intersectionRatio >= 0.98) {
          menuToggle.setAttribute("aria-expanded", "true");
        } else if (hasSeenVisible && entry.intersectionRatio < visibleThreshold) {
          finishCloseDrawer();
        }
      }, { root: navDrawer, threshold: [visibleThreshold, 0.98] });
      drawerObserver.observe(drawerSheet);
    }

    if (drawerScroller && drawerSheet && !supportsDrawerScrollTimeline) {
      drawerScroller.addEventListener("scroll", function () {
        var w = drawerSheet.offsetWidth || 1;
        var ratio = Math.max(0, Math.min(1, drawerScroller.scrollLeft / w));
        navDrawer.style.setProperty("--drawer-backdrop", String(ratio));
      }, { passive: true });
    }

    menuToggle.addEventListener("click", openDrawer);
    if (navDrawerClose) {
      navDrawerClose.addEventListener("click", function () { closeDrawer(false); });
    }

    navDrawer.addEventListener("click", function (e) {
      if (drawerSheet && !drawerSheet.contains(e.target)) {
        closeDrawer(false);
      }
    });

    navDrawer.addEventListener("cancel", function (e) {
      if (e.cancelable) {
        e.preventDefault();
        closeDrawer(false);
      } else {
        finishCloseDrawer();
      }
    });

    navDrawer.addEventListener("close", function () {
      menuToggle.setAttribute("aria-expanded", "false");
      hasSeenVisible = false;
    });

    if (drawerSheet) {
      drawerSheet.querySelectorAll("a[href]").forEach(function (link) {
        link.addEventListener("click", function (e) {
          var href = link.getAttribute("href") || "";
          if (href.charAt(0) === "#") {
            e.preventDefault();
            var target = href.length > 1 ? document.querySelector(href) : null;
            closeDrawer(true);
            if (target) {
              var reduce = window.matchMedia("(prefers-reduced-motion: reduce)").matches;
              target.scrollIntoView({ behavior: reduce ? "auto" : "smooth" });
              try { history.replaceState(null, "", href); } catch (err) {}
            }
          } else {
            closeDrawer(true);
          }
        });
      });
    }

    var desktopMQ = window.matchMedia("(min-width: 861px)");
    var onDesktopChange = function (e) {
      if (e.matches && navDrawer.open) closeDrawer(true);
    };
    if (desktopMQ.addEventListener) desktopMQ.addEventListener("change", onDesktopChange);
  }
})();
