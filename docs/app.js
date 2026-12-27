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
      "nav.performance": "For Power Users",
      "nav.sync": "Devices & Sync",
      "nav.format": "Open Format",
      "nav.download": "Download",
      "nav.privacy": "Privacy",
      "nav.support": "Support",
      "nav.menu": "Menu",
      "nav.closeMenu": "Close menu",
      "nav.home": "Overview",
      "media.zoom": "Zoom",
      "hero.badge": "Free Forever · Works Offline · No Account Needed",
      "hero.title": "One Quiet Paper Notebook for Your Diary, Sketches & Books.",
      "hero.lead": "Write daily diaries, sketch page by page with Apple Pencil or S Pen, read EPUB & PDF books, and draft stories — saved in ordinary folders you own forever on iPad, iPhone, Android, Mac, Windows, and Linux.",
      "hero.ctaDownload": "Download Silex",
      "hero.ctaAndroidBeta": "Android Beta (Google Play)",
      "hero.ctaFormat": "For Power Users",
      "hero.ctaGithub": "GitHub",
      "m1.label": "Lighter on Your Battery",
      "m1.sub": "Uses a fraction of the memory of web-based note apps",
      "m2.label": "Instant Search",
      "m2.sub": "Find any diary page, quote, or sketch in a blink",
      "m3.label": "Direct Wi-Fi Sync",
      "m3.sub": "Scan a QR code to sync straight between your own devices",
      "m4.label": "Compact iPad & iPhone App",
      "m4.sub": "24.1 MB on the App Store · Notes, ink, books & sync all built in",
      "feat.kicker": "Simple Like Real Paper",
      "feat.title": "Write, Sketch, Read & Keep Everything Yours.",
      "feat.lead": "No accounts, no subscriptions, no confusing setup. Every diary page, sketch, and book stays in ordinary folders you own forever.",
      "tab.daily": "Diary & Writing",
      "tab.books": "Books & PDF",
      "tab.ink": "Paper Sketchbook",
      "tab.sync": "Wi-Fi QR Sync",
      "f1.title": "Daily Diary, Calm Writing & Sketches Underneath",
      "f1.desc": "Open today's diary in one tap, write essays or drafts in distraction-free Typewriter mode, and doodle freely right underneath your words.",
      "f1.b1": "One tap opens today's diary with a visual calendar to look back on past days",
      "f1.b2": "Photos you drop into a note automatically stay together when you rename or move it",
      "f1.b3": "Add a hand-drawn sketch right below any diary entry or note across all 6 platforms",
      "f1.b4": "Export any diary page or favorite quote as a warm paper share card (PNG) in one click",
      "f2.title": "Built-In Offline Bookshelf & PDF Annotations",
      "f2.desc": "Drop EPUB or PDF books into your folder to read right away in warm paper, dark, or E-Ink themes — and save favorite quotes directly into today's diary.",
      "f2.b1": "Browse your books by reading history, author, folder, or language with instant cover loading",
      "f2.b2": "5 eye-friendly paper & dark themes, font & spacing controls, chapters, and bookmarks",
      "f2.b3": "One-click Quote-to-Note saves any highlighted passage straight into today's diary",
      "f2.b4": "Highlight, add sticky notes, or draw directly on PDFs with Apple Pencil — saved cleanly inside the PDF",
      "f3.title": "Real Paper Pages, Never a Messy Infinite Void",
      "f3.desc": "Flip through crisp A5, B5, A4, or 3:4 sheets (Grid, Ruled, Dotted, Blank) with silky Apple Pencil & S Pen feel that stays cool and battery-friendly.",
      "f3.b1": "Fountain pen, ballpoint, brush, pencil, highlighter, layers, and text boxes on real sheets",
      "f3.b2": "On iPhone, sketchbooks open safely in view-only mode so pocket taps never ruin your drawing",
      "f3.b3": "Share any page as a crisp image (PNG) or export your whole notebook as a multi-page PDF",
      "f3.b4": "Saved in an open, forever-readable format — your drawings are never locked behind a paywall",
      "f4.title": "Direct Wi-Fi Sync — No Cloud Account, No Monthly Fee",
      "f4.desc": "Connect your iPad, iPhone, Android, Mac, Windows, and Linux devices on the same Wi-Fi by scanning a QR code — or simply store your folder in iCloud Drive.",
      "f4.b1": "Syncs directly between your own devices over Wi-Fi — your diary never sits on someone else's server",
      "f4.b2": "Draw on two devices safely without losing strokes — edits merge cleanly automatically",
      "f4.b3": "Everything stays as ordinary clean folders you can back up anywhere anytime",
      "f4.b4": "Built-in safety guard pauses sync automatically if many files are accidentally removed at once",
      "qs.kicker": "New in v1.0.10 · Hardcover Bookshelf, Cover Lookup, Built-in Tailscale & Terminal Edit",
      "qs.title": "Tactile Bookshelf, Multi-Column Reading & Effortless Remote Sync Across All 6 Platforms.",
      "qs.lead": "Enjoy hardcover book cards, multi-column EPUB spreads, online cover lookup embedded right into your books, optional built-in Tailscale remote sync tucked cleanly in Advanced Settings, and opt-in terminal live editing in silex -cli — 100% free across macOS, Linux, Windows, iPad, iPhone & Android.",
      "qs.cap1": "First-Run Welcome Onboarding · Custom default folder & Close Current Vault",
      "qs.cap2": "Built-In Illustrated Demo Guide (00_User_Guide.md) with embedded diagrams",
      "qs.cap3": "Unified Sidebar Settings · All vault & sync controls in one calm place",
      "qs.cap4": "Nearby LAN Click-to-Pair & Receive QR across macOS, Linux, Windows & iOS",
      "qs.c1Tag": "Onboarding & Demo Vault",
      "qs.c1Title": "Zero-Guesswork First Launch",
      "qs.c1Desc": "Pick an existing folder, create a vault anywhere with live full-path preview, pull from another device, or open the illustrated Demo Vault — and return anytime via Close Current Vault in Settings.",
      "qs.c2Tag": "Windows 10/11 · x64 & ARM64",
      "qs.c2Title": "Full Native Windows & ConPTY CLI",
      "qs.c2Desc": "Ships for both x64 and ARM64 as a zero-UAC per-user NSIS installer (28 / 31 MB) and self-contained Portable ZIP (38 / 47 MB) with PDFium, embedded Tailscale, ConPTY silex -cli, UTF-8 NTFS safety, and automatic one-click Windows Defender Firewall allow.",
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
      "dl.lead": "Pick your platform below. Releases ship Homebrew Cask & signed Apple Silicon macOS packages, 5 Linux formats, native Windows 10/11 installers, Android Google Play Closed Testing & signed APK, a zero-compile Nix Flake, and the universal iPad & iPhone app.",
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
      "nav.features": "特色功能",
      "nav.cli": "終端機 CLI",
      "nav.performance": "給進階玩家",
      "nav.sync": "裝置與同步",
      "nav.format": "開放格式",
      "nav.download": "立即下載",
      "nav.privacy": "隱私權",
      "nav.support": "使用說明",
      "nav.menu": "選單",
      "nav.closeMenu": "關閉選單",
      "nav.home": "首頁總覽",
      "media.zoom": "放大檢視",
      "hero.badge": "永久免費 · 斷網可用 · 無須註冊帳號",
      "hero.title": "一本裝得下日記、手繪與藏書的溫潤紙感筆記本。",
      "hero.lead": "寫每日日記、用 Apple Pencil 或 S Pen 翻頁畫手帳、讀 EPUB 與 PDF 電子書並摘錄金句——所有檔案都存在你自己的資料夾中，涵蓋 iPad、iPhone、Android、Mac、Windows 與 Linux。",
      "hero.ctaDownload": "免費下載 Silex",
      "hero.ctaAndroidBeta": "Android 測試版（Google Play）",
      "hero.ctaFormat": "給進階玩家與開發者",
      "hero.ctaGithub": "GitHub",
      "m1.label": "省電不發燙",
      "m1.sub": "記憶體佔用僅為常見網頁套殼筆記的五分之一",
      "m2.label": "瞬間翻找記憶",
      "m2.sub": "幾千篇日記、筆記與書摘一秒搜出",
      "m3.label": "同 Wi-Fi 秒速同步",
      "m3.sub": "掃一下 QR 碼即可在自己的裝置間直接同步",
      "m4.label": "輕巧 iPad 與 iPhone App",
      "m4.sub": "App Store 僅 24.1 MB · 筆記、手繪、書架與同步全內建",
      "feat.kicker": "像翻開一本真正的紙質本子",
      "feat.title": "寫日記、畫手帳、讀書摘錄，永遠屬於你。",
      "feat.lead": "不用註冊帳號、沒有月費訂閱、不用研究複雜設定。所有文字、圖片、書本與手繪都以普通檔案留在你手裡。",
      "tab.daily": "日記與寫作",
      "tab.books": "書架與閱讀",
      "tab.ink": "紙本手繪手帳",
      "tab.sync": "同 Wi-Fi 掃碼同步",
      "f1.title": "每日日記、專注寫作與文末隨手塗鴉",
      "f1.desc": "點一下開啟今日日記、用居中打字機模式專心寫隨筆或小說，還能在文字下方直接加上手繪草圖。",
      "f1.b1": "一鍵打開今日日記，用視覺化日曆回看每天的點滴",
      "f1.b2": "貼進筆記的照片自動跟著筆記更名與搬移，永遠不遺失",
      "f1.b3": "在 iPad、iPhone、Android、Mac、Windows 與 Linux 皆可於文末加上手繪草圖",
      "f1.b4": "一鍵把日記或書摘匯出為暖紙質感分享卡（PNG），隨時發給朋友",
      "f2.title": "離線電子書書架與順手 PDF 批註",
      "f2.desc": "把 EPUB 或 PDF 放進資料夾就能直接閱讀，提供暖紙、柔和深色與純白電子紙主題，劃線金句一鍵收進今日日記。",
      "f2.b1": "依最近閱讀、作者、資料夾或語言輕鬆瀏覽所有藏書",
      "f2.b2": "5 款護眼紙面與深色主題、中西文字體與行距微調、目錄與書籤",
      "f2.b3": "一鍵「摘錄至今日日記」，把喜歡的句子直接收進日記裡",
      "f2.b4": "支援螢光標記、便利貼、文字框與 Apple Pencil 手寫批註，直接存入原 PDF",
      "f3.title": "真實紙本分頁手帳，告別迷失的無限畫布",
      "f3.desc": "固定 A5、B5、A4 與 3:4 紙張（方格、橫線、點陣、空白），搭配 Apple Pencil 與 S Pen 順滑書寫，長時間作畫也不發燙。",
      "f3.b1": "鋼筆、原子筆、毛筆、鉛筆、螢光筆、圖層與文字方塊一應俱全",
      "f3.b2": "iPhone 上以安心唯讀模式翻閱與縮放，外出回看絕不怕口袋誤觸",
      "f3.b3": "一鍵分享高清圖片（PNG）或匯出多頁向量 PDF",
      "f3.b4": "採用開放格式保存，你的手繪心血永遠不會被軟體綁死",
      "f4.title": "同 Wi-Fi 掃碼直傳——免雲端帳號、免月費",
      "f4.desc": "讓手機、平板與電腦連上同一個 Wi-Fi，掃一下 QR 碼即可自動互通；使用 Apple 裝置也能直接把資料夾存進 iCloud Drive。",
      "f4.b1": "裝置間直接同步，日記與草稿絕不經過陌生人的雲端伺服器",
      "f4.b2": "多台裝置同時手繪也能安全合併，不怕互相覆蓋遺失筆跡",
      "f4.b3": "純淨普通資料夾結構，隨時複製到硬碟或雲端備份都安心",
      "f4.b4": "內建防誤刪保護，偵測到一次刪除過多檔案時自動暫停同步",
      "qs.kicker": "v1.0.10 全新登場 · 精裝書架、封面補全、內建遠端直連與終端機編輯",
      "qs.title": "精裝紙書觸感書架、雙欄攤開閱讀與全六平台無縫同步。",
      "qs.lead": "全新精裝硬殼書卡與電腦／平板多欄攤開閱讀，支援聯網搜尋封面並直接寫入電子書同步；進階設定內建 Tailscale 遠端直連（自動避讓系統 VPN），終端機 silex -cli 新增可選即時編輯模式，全六平台永久免費。",
      "qs.cap1": "初次啟動歡迎引導 · 自訂預設儲存路徑與隨時關閉目前知識庫",
      "qs.cap2": "內建示範庫圖文操作手冊（00_User_Guide.md）與內嵌架構示意圖",
      "qs.cap3": "統一左側設定面板 · 集中管理知識庫、同步裝置與五語言切換",
      "qs.cap4": "區網裝置一點即填、雙擊發起配對，全面支援 macOS、Linux、Windows 與 iOS",
      "qs.c1Tag": "新手引導與示範庫",
      "qs.c1Title": "零門檻初次上手體驗",
      "qs.c1Desc": "開啟既有資料夾、自訂路徑建立新知識庫（即時預覽完整路徑）、從其他裝置同步或先體驗內建圖文示範庫；隨時可透過「關閉目前知識庫」回到引導頁。",
      "qs.c2Tag": "Windows 10/11 · x64 與 ARM64",
      "qs.c2Title": "完整原生 Windows 與 ConPTY CLI",
      "qs.c2Desc": "同步提供 x64 與原生 ARM64 免管理員權限 NSIS 安裝包（28 / 31 MB）與免安裝可攜壓縮包（38 / 47 MB），內建 PDFium、Tailscale 遠端直連、ConPTY 終端機瀏覽／編輯、UTF-8 路徑保護與 Windows 防火牆一鍵放行。",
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
      "dl.lead": "選擇您的平台。提供 macOS Homebrew Cask 與 Apple Silicon 公證套件、5 種 Linux 原生格式、原生 Windows 10/11 安裝包、Android Google Play 封閉測試與簽章 APK、免編譯 Nix Flake 與 iPad / iPhone 通用版（App Store 上架名 SilexNib）。",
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
      "nav.performance": "上級者向け",
      "nav.sync": "同期",
      "nav.format": "オープン仕様",
      "nav.download": "ダウンロード",
      "nav.privacy": "プライバシー",
      "nav.support": "ヘルプ",
      "nav.menu": "メニュー",
      "nav.closeMenu": "メニューを閉じる",
      "nav.home": "概要",
      "media.zoom": "拡大",
      "hero.badge": "完全無料 · オフライン対応 · アカウント不要",
      "hero.title": "日記も、手描きも、読書も、これ一冊。",
      "hero.lead": "毎日の日記、Apple Pencil や S Pen での紙のような手帳スケッチ、EPUB・PDF 読書と引用メモ、落ち着いた執筆を iPad・iPhone・Android・Mac・Windows・Linux で。データは普通のフォルダとしてずっと自分の手元に。",
      "hero.ctaDownload": "Silex をダウンロード",
      "hero.ctaAndroidBeta": "Android ベータ（Google Play）",
      "hero.ctaFormat": "上級者・開発者向け",
      "hero.ctaGithub": "GitHub",
      "m1.label": "電池にやさしく発熱しにくい",
      "m1.sub": "Web ベースアプリに比べて圧倒的に省メモリ",
      "m2.label": "一瞬で見つかる検索",
      "m2.sub": "何千もの日記・読書メモ・スケッチを即座に検索",
      "m3.label": "同じ Wi-Fi でかんたん同期",
      "m3.sub": "QR コードをスキャンするだけで端末間を直接同期",
      "m4.label": "軽量な iPad & iPhone アプリ",
      "m4.sub": "App Store わずか 24.1 MB · ノート・手描き・読書・同期を内蔵",
      "feat.kicker": "本物の紙のノートのように",
      "feat.title": "書く、描く、読む——ずっと自分の手元に。",
      "feat.lead": "アカウント登録もサブスクも複雑な設定も不要。すべてのノート・手描き・本は普通のファイルとして手元に残ります。",
      "tab.daily": "日記と執筆",
      "tab.books": "本棚と読書",
      "tab.ink": "紙の手描き手帳",
      "tab.sync": "Wi-Fi QR 同期",
      "f1.title": "毎日の日記と、文章の下に添える手描きスケッチ",
      "f1.desc": "ワンタップで今日の日記を開き、タイプライターモードで落ち着いて執筆。文章のすぐ下に自由なイラストやメモも描けます。",
      "f1.b1": "ワンタップで今日の日記へ、カレンダーから過去の日々もすぐ振り返れます",
      "f1.b2": "ノートに入れた写真も名前変更や移動に自動で追従します",
      "f1.b3": "日記や記事の下に手描きページを添えて、全 6 プラットフォームで閲覧可能",
      "f1.b4": "日記や読書メモを温かみのある紙カード画像（PNG）としてワンクリック書き出し",
      "f2.title": "オフライン本棚＆そのまま書き込める PDF",
      "f2.desc": "EPUB や PDF をフォルダに入れるだけで紙のような心地よい読書体験。心に残った一節はワンタップで今日の日記へ。",
      "f2.b1": "最近読んだ本・著者・フォルダ・言語ですぐ探せる軽快な本棚",
      "f2.b2": "目に優しい 5 種の紙・ダークテーマ、文字サイズや行間の微調整、目次＆しおり",
      "f2.b3": "ワンクリックで引用文と出典を今日の日記へ自動保存",
      "f2.b4": "ハイライト・付箋・Apple Pencil 手書き注釈をそのまま PDF に保存",
      "f3.title": "迷わない、紙のようにめくるページ手帳",
      "f3.desc": "A5・B5・A4・3:4 の定型用紙（方眼・横罫・ドット・白紙）を 1 ページずつめくりながら、Apple Pencil / S Pen で滑らかに描けます。",
      "f3.b1": "万年筆・ボールペン・筆ペン・鉛筆・蛍光ペン・レイヤー・テキスト枠に対応",
      "f3.b2": "iPhone では安全な閲覧専用で開き、移動中の誤タッチを防止",
      "f3.b3": "描いたページは高画質画像（PNG）や複数ページ PDF でいつでも共有",
      "f3.b4": "オープンな形式で保存されるため、大切な手描きがロックインされません",
      "f4.title": "同じ Wi-Fi で QR 同期 — クラウドも月額課金も不要",
      "f4.desc": "同じ Wi-Fi 上で QR コードをスキャンするだけで iPad・iPhone・Android・PC を直接同期。Apple 端末は iCloud Drive フォルダでも自動同期できます。",
      "f4.b1": "自分の端末同士で直接同期——日記が他人のサーバーに置かれることはありません",
      "f4.b2": "複数端末で同時に描いても筆跡が消えずに自動で統合されます",
      "f4.b3": "普通のフォルダ構造のままなので、バックアップや引っ越しもかんたん",
      "f4.b4": "大量削除を検知すると自動で同期を一時停止する安心の保護機能付き",
      "qs.kicker": "v1.0.10 の新機能 · ハードカバー本棚、表紙取得、内蔵 Tailscale＆端末編集",
      "qs.title": "紙の質感ある本棚・見開き読書＆全 6 プラットフォームの快適リモート同期。",
      "qs.lead": "背表紙と赤しおり付きのハードカバー本棚、PC/タブレットの見開き EPUB 読書、表紙検索と EPUB への直接埋め込み、詳細設定に収めた内蔵 Tailscale リモート同期、silex -cli の任意ライブ編集モードを全 6 プラットフォームで無料提供。",
      "qs.cap1": "初回ウェルカム画面 · 保存先カスタマイズ＆「現在の保管庫を閉じる」",
      "qs.cap2": "内蔵デモ保管庫の図解ガイド（00_User_Guide.md）と埋め込み構成図",
      "qs.cap3": "統合サイドバー設定 · 保管庫・同期・5 言語切替を 1 か所に集約",
      "qs.cap4": "LAN 自動検出でクリック入力・ダブルクリック接続（macOS / Linux / Windows / iOS）",
      "qs.c1Tag": "初回ガイド & デモ",
      "qs.c1Title": "直感的なセットアップ体験",
      "qs.c1Desc": "既存フォルダを開く、保存先を選んで新規作成、別端末から同期、図解付きデモ保管庫の試用まで 1 画面で完結。設定の「現在の保管庫を閉じる」でいつでも戻れます。",
      "qs.c2Tag": "Windows 10/11 · x64 & ARM64",
      "qs.c2Title": "完全ネイティブ Windows & ConPTY CLI",
      "qs.c2Desc": "x64・ARM64 双方に管理者権限不要の NSIS インストーラ（28 / 31 MB）とポータブル ZIP（38 / 47 MB）を提供。PDFium・内蔵 Tailscale・ConPTY silex -cli・Windows ファイアウォールワンクリック許可に対応。",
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
      "dl.lead": "お使いのプラットフォームを選択してください。macOS（Homebrew Cask / DMG / ZIP）、5 種の Linux パッケージ、Windows 10/11、Android（Google Play クローズドテスト / APK）、Nix Flake、App Store（掲載名：SilexNib）をサポート。",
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
      "nav.features": "기능",
      "nav.cli": "터미널 CLI",
      "nav.performance": "고급 사용자",
      "nav.sync": "기기 및 동기화",
      "nav.format": "오픈 규격",
      "nav.download": "다운로드",
      "nav.privacy": "개인정보",
      "nav.support": "도움말",
      "nav.menu": "메뉴",
      "nav.closeMenu": "메뉴 닫기",
      "nav.home": "개요",
      "media.zoom": "확대",
      "hero.badge": "평생 무료 · 오프라인 작동 · 회원가입 없음",
      "hero.title": "일기, 손그림, 독서를 한 권의 종이 노트에.",
      "hero.lead": "매일의 일기, Apple Pencil·S Pen 종이 다이어리 스케치, EPUB·PDF 독서와 인용 메모, 집중 글쓰기를 iPad·iPhone·Android·Mac·Windows·Linux에서 일반 폴더 파일 그대로 영원히 보관하세요.",
      "hero.ctaDownload": "Silex 다운로드",
      "hero.ctaAndroidBeta": "Android 베타 (Google Play)",
      "hero.ctaFormat": "고급 사용자 및 개발자",
      "hero.ctaGithub": "GitHub",
      "m1.label": "발열 적고 가벼운 배터리",
      "m1.sub": "웹 기반 노트 앱보다 훨씬 적은 메모리 사용",
      "m2.label": "눈 깜짝할 새 검색",
      "m2.sub": "수천 개의 일기·독서 메모·손그림을 즉시 검색",
      "m3.label": "같은 Wi-Fi로 빠른 동기화",
      "m3.sub": "QR 코드만 스캔해 내 기기끼리 직접 동기화",
      "m4.label": "가벼운 iPad & iPhone 앱",
      "m4.sub": "App Store 단 24.1 MB · 노트·필기·독서·동기화 모두 내장",
      "feat.kicker": "진짜 종이 노트처럼 편안하게",
      "feat.title": "쓰고, 그리고, 읽고 — 온전히 내 것으로.",
      "feat.lead": "회원가입, 월 구독, 복잡한 설정이 없습니다. 모든 글과 그림과 책이 일반 폴더 파일로 내 기기에 남습니다.",
      "tab.daily": "일기 및 글쓰기",
      "tab.books": "책장 및 독서",
      "tab.ink": "종이 스케치북",
      "tab.sync": "Wi-Fi QR 동기화",
      "f1.title": "매일의 일기, 차분한 글쓰기와 글 아래 손그림",
      "f1.desc": "탭 한 번으로 오늘의 일기를 열고, 타자기 집중 모드로 에세이나 이야기를 쓰며, 글 바로 아래에 자유롭게 그림을 곁들여 보세요.",
      "f1.b1": "한 번의 탭으로 오늘 일기 시작, 달력으로 지난 기록을 한눈에 확인",
      "f1.b2": "노트에 넣은 사진은 이름을 바꾸거나 옮겨도 자동으로 함께 따라다닙니다",
      "f1.b3": "모든 일기와 노트 아래에 손그림 스케치를 붙여 전 6개 기기에서 감상",
      "f1.b4": "일기나 마음에 든 문장을 따뜻한 종이 카드 이미지(PNG)로 한 번에 저장",
      "f2.title": "오프라인 책장 및 편리한 PDF 필기",
      "f2.desc": "EPUB·PDF 책을 폴더에 넣으면 따뜻한 종이·다크·E-Ink 테마로 바로 읽고, 인상 깊은 문장은 오늘 일기에 바로 저장할 수 있습니다.",
      "f2.b1": "최근 읽은 책·저자·폴더·언어별로 빠르게 탐색하는 쾌적한 서재",
      "f2.b2": "눈이 편안한 5가지 종이·다크 테마, 글꼴/줄간격 조절, 목차와 북마크",
      "f2.b3": "원클릭으로 마음에 든 책 구절과 출처를 오늘 일기에 저장",
      "f2.b4": "형광펜·스티커 메모·Apple Pencil 필기를 PDF 파일 안에 깔끔하게 저장",
      "f3.title": "무한 캔버스가 아닌 진짜 종이 한 장 한 장",
      "f3.desc": "A5·B5·A4·3:4 정형 종이(모눈·줄노트·점선·백지)를 넘기며 Apple Pencil과 S Pen으로 발열 없이 부드럽게 쓰고 그리세요.",
      "f3.b1": "만년필·볼펜·붓펜·연필·형광펜·레이어·텍스트 상자 지원",
      "f3.b2": "iPhone에서는 안전한 읽기 전용으로 열어 주머니 오작동 방지",
      "f3.b3": "그린 페이지를 선명한 이미지(PNG)나 다중 페이지 PDF로 바로 공유",
      "f3.b4": "열린 형식으로 저장되어 소중한 손글씨가 특정 앱에 묶이지 않습니다",
      "f4.title": "같은 Wi-Fi에서 QR 동기화 — 클라우드·월정액 없음",
      "f4.desc": "같은 Wi-Fi에서 QR 코드만 스캔하면 iPad·iPhone·Android·PC끼리 직접 동기화되며, Apple 기기는 iCloud Drive 폴더로도 자동 동기화됩니다.",
      "f4.b1": "내 기기끼리 직접 동기화 — 일기가 외부 서버에 저장되지 않습니다",
      "f4.b2": "두 기기에서 동시에 그려도 획이 사라지지 않고 안전하게 합쳐집니다",
      "f4.b3": "깨끗한 일반 폴더 구조 그대로 언제든 자유롭게 백업 가능",
      "f4.b4": "실수로 많은 파일이 삭제되면 동기화를 자동 일시 중지하는 안전 보호 장치",
      "qs.kicker": "v1.0.10 신규 · 하드커버 서재, 표지 검색, 내장 Tailscale & 터미널 편집",
      "qs.title": "종이책 질감의 서재, 다단 펼침 독서 & 6개 플랫폼 원격 직결 동기화.",
      "qs.lead": "하드커버 책등과 책갈피 리본, PC·태블릿 다단 EPUB 펼침 보기, 온라인 표지 검색 및 EPUB 직접 내장, 고급 설정에 정돈된 내장 Tailscale 원격 동기화, silex -cli 선택형 라이브 편집 모드를 6개 플랫폼에서 모두 무료로 이용하세요.",
      "qs.cap1": "첫 실행 환영 화면 · 기본 저장 위치 설정 및 현재 보관함 닫기",
      "qs.cap2": "내장 데모 보관함 일러스트 사용자 가이드(00_User_Guide.md)",
      "qs.cap3": "통합 사이드바 설정 · 보관함·동기화·5개 언어 전환을 한곳에",
      "qs.cap4": "LAN 기기 클릭 주소 자동 입력 & 더블클릭 즉시 페어링",
      "qs.c1Tag": "온보딩 & 데모 보관함",
      "qs.c1Title": "망설임 없는 첫 설정",
      "qs.c1Desc": "기존 폴더 열기, 원하는 경로에 새 보관함 생성, 다른 기기에서 동기화, 일러스트 데모 체험을 한 화면에서 제공하며 설정의 '현재 보관함 닫기'로 언제든 돌아올 수 있습니다.",
      "qs.c2Tag": "Windows 10/11 · x64 & ARM64",
      "qs.c2Title": "네이티브 Windows & ConPTY CLI",
      "qs.c2Desc": "x64·ARM64 모두 UAC 불필요 사용자 설치 파일(28 / 31 MB)과 포터블 ZIP(38 / 47 MB)으로 제공하며 PDFium, 내장 Tailscale, ConPTY silex -cli, Windows 방화벽 원클릭 허용을 내장했습니다.",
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
      "dl.lead": "플랫폼을 선택하세요. Apple Silicon macOS(Homebrew Cask / DMG / ZIP), 5종 Linux 네이티브 패키지, Windows 10/11, Android(Google Play 비공개 테스트 / APK), Nix Flake 및 App Store(등록명: SilexNib)를 지원합니다.",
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
      "nav.performance": "Für Power-User",
      "nav.sync": "Geräte & Sync",
      "nav.format": "Offenes Format",
      "nav.download": "Download",
      "nav.privacy": "Datenschutz",
      "nav.support": "Hilfe",
      "nav.menu": "Menü",
      "nav.closeMenu": "Menü schließen",
      "nav.home": "Übersicht",
      "media.zoom": "Zoom",
      "hero.badge": "Dauerhaft Gratis · Offline · Ohne Konto",
      "hero.title": "Ein ruhiges Papier-Notizbuch für Tagebuch, Skizzen & Bücher.",
      "hero.lead": "Schreibe Tagebuch, skizziere Seite für Seite mit Apple Pencil oder S Pen, lies EPUB- & PDF-Bücher und sammle Ideen — gespeichert als normale Ordner auf iPad, iPhone, Android, Mac, Windows und Linux.",
      "hero.ctaDownload": "Silex herunterladen",
      "hero.ctaAndroidBeta": "Android-Beta (Google Play)",
      "hero.ctaFormat": "Für Power-User",
      "hero.ctaGithub": "GitHub",
      "m1.label": "Schont Akku & Speicher",
      "m1.sub": "Braucht nur einen Bruchteil des Speichers von Web-Apps",
      "m2.label": "Sofortige Suche",
      "m2.sub": "Finde jeden Tagebucheintrag, jedes Zitat und jede Skizze sofort",
      "m3.label": "Direkter WLAN-Sync",
      "m3.sub": "QR-Code scannen und direkt zwischen deinen Geräten abgleichen",
      "m4.label": "Kompakte iPad- & iPhone-App",
      "m4.sub": "Nur 24,1 MB im App Store · Notizen, Skizzen, Bücher & Sync integriert",
      "feat.kicker": "So einfach wie echtes Papier",
      "feat.title": "Schreiben, Zeichnen, Lesen — ganz deins.",
      "feat.lead": "Kein Konto, kein Abo, keine komplizierte Einrichtung. Alles bleibt als normale Datei für immer auf deinen Geräten.",
      "tab.daily": "Tagebuch & Schreiben",
      "tab.books": "Bücher & PDF",
      "tab.ink": "Papier-Skizzenbuch",
      "tab.sync": "WLAN-QR-Sync",
      "f1.title": "Tagebuch, ruhiges Schreiben & Skizzen direkt darunter",
      "f1.desc": "Öffne dein heutiges Tagebuch mit einem Klick, schreibe im zentrierten Schreibmaschinenmodus und skizziere direkt unter deinem Text.",
      "f1.b1": "Ein Tipp öffnet das heutige Tagebuch mit übersichtlichem Kalender für frühere Tage",
      "f1.b2": "Eingefügte Fotos bleiben beim Umbenennen und Verschieben automatisch zusammen",
      "f1.b3": "Begleitende Handskizzen erscheinen direkt unter deinem Text auf allen 6 Plattformen",
      "f1.b4": "Exportiere Einträge oder Zitate mit einem Klick als warme Papierkarte (PNG)",
      "f2.title": "Offline-Bücherregal & direkte PDF-Notizen",
      "f2.desc": "Lege EPUB- oder PDF-Bücher in deinen Ordner, lies in warmen Papier-, Dunkel- oder E-Ink-Farben und übernimm Lieblingszitate ins Tagebuch.",
      "f2.b1": "Stöbere nach zuletzt gelesen, Autor, Ordner oder Sprache mit sofortigen Covern",
      "f2.b2": "5 augenschonende Papier- & Dunkel-Designs, Schrift- & Abstandseinstellungen, Inhaltsverzeichnis",
      "f2.b3": "Ein Klick speichert markierte Zitate samt Buchtitel direkt im heutigen Tagebuch",
      "f2.b4": "Markierungen, Haftnotizen und Apple-Pencil-Striche direkt in der PDF-Datei gespeichert",
      "f3.title": "Echte Papierseiten statt endloser Fläche",
      "f3.desc": "Feste A5-, B5-, A4- und 3:4-Seiten (Karo, Linien, Punkte, Blanko) mit butterweichem Apple-Pencil- & S-Pen-Gefühl ohne Überhitzen.",
      "f3.b1": "Füller, Kugelschreiber, Pinsel, Bleistift, Marker, Ebenen und Textfelder",
      "f3.b2": "Auf dem iPhone sicher im reinen Ansichtsmodus gegen versehentliche Striche",
      "f3.b3": "Teile einzelne Seiten als Bild (PNG) oder das ganze Buch als mehrseitiges PDF",
      "f3.b4": "Offen gespeichert — deine Zeichnungen bleiben für immer lesbar ohne Abo-Zwang",
      "f4.title": "Direkter WLAN-Sync — ohne Cloud-Konto und Monatsgebühr",
      "f4.desc": "Verbinde iPad, iPhone, Android, Mac, Windows und Linux im selben WLAN per QR-Code — oder speichere deinen Ordner einfach in iCloud Drive.",
      "f4.b1": "Synchronisiert direkt zwischen deinen eigenen Geräten ohne fremde Cloud-Server",
      "f4.b2": "Paralleles Zeichnen auf mehreren Geräten wird automatisch verlustfrei zusammengeführt",
      "f4.b3": "Normale saubere Ordner, die du jederzeit überall sichern kannst",
      "f4.b4": "Eingebauter Schutz pausiert die Synchronisierung automatisch bei versehentlichem Massenlöschen",
      "qs.kicker": "Neu in v1.0.10 · Hardcover-Regal, Cover-Suche, integriertes Tailscale & Terminal-Editor",
      "qs.title": "Haptisches Bücherregal, mehrspaltiges Lesen & Fern-Sync auf allen 6 Plattformen.",
      "qs.lead": "Genießen Sie Hardcover-Buchkarten, mehrspaltige EPUB-Ansichten, Online-Cover-Suche direkt eingebettet in EPUB-Dateien, optionales integriertes Tailscale in den erweiterten Einstellungen sowie opt-in Live-Bearbeitung in silex -cli — dauerhaft kostenlos auf allen 6 Plattformen.",
      "qs.cap1": "Willkommens-Onboarding · Eigener Standardordner & Tresor schließen",
      "qs.cap2": "Illustrierte Demo-Anleitung (00_User_Guide.md) mit eingebetteten Diagrammen",
      "qs.cap3": "Einheitliche Seitenleisten-Einstellungen · Tresore, Sync & 5 Sprachen",
      "qs.cap4": "LAN-Geräte per Klick übernehmen oder per Doppelklick direkt koppeln",
      "qs.c1Tag": "Onboarding & Demo-Tresor",
      "qs.c1Title": "Klarer Start ohne Umwege",
      "qs.c1Desc": "Bestehenden Ordner öffnen, neuen Tresor mit Pfadvorschau anlegen, von anderem Gerät synchronisieren oder die illustrierte Demo erkunden — jederzeit rückkehrbar über „Aktuellen Tresor schließen“.",
      "qs.c2Tag": "Windows 10/11 · x64 & ARM64",
      "qs.c2Title": "Natives Windows & ConPTY-CLI",
      "qs.c2Desc": "Verfügbar für x64 und ARM64 als Benutzer-Installer ohne Admin-Zwang (28 / 31 MB) und Portable-ZIP (38 / 47 MB) mit PDFium, integriertem Tailscale, ConPTY-CLI (silex -cli) und Ein-Klick-Freigabe für die Windows-Firewall.",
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
      "dl.lead": "Wählen Sie Ihre Plattform: Apple-Silicon-macOS (Homebrew Cask / DMG / ZIP), 5 Linux-Paketformate, Windows 10/11, Android (Google Play Beta / APK), Nix Flake und App Store (Eintrag: SilexNib).",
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
