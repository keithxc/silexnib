<p align="center">
  <img src="../docs/assets/silexnib.svg" width="84" height="84" alt="Silex ロゴ" />
</p>

<h1 align="center">Silex</h1>

<p align="center">
  <strong>オフラインローカル Markdown・ページ単位手書きノート・サーバーレス同期 — 完全無料。</strong>
</p>

<p align="center">
  <a href="../README.md">English</a> ·
  <a href="README.zh-TW.md">繁體中文（台灣）</a> ·
  日本語 ·
  <a href="README.ko.md">한국어</a> ·
  <a href="README.de.md">Deutsch</a>
</p>

<p align="center">
  <a href="https://keithxc.github.io/silexnib/"><strong>公式サイト＆ダウンロード</strong></a> ·
  <a href="https://github.com/keithxc/silexnib/releases">Releases</a> ·
  <a href="https://keithxc.github.io/silexnib/#dl-android">Google Play ベータ (Android)</a> ·
  <a href="https://apps.apple.com/app/silexnib/id6839505185">App Store (SilexNib)</a> ·
  <a href="../spec/FORMAT.md">オープン手書き仕様 (ILP1 / .snb)</a> ·
  <a href="https://keithxc.github.io/silexnib/privacy.html">プライバシーポリシー</a> ·
  <a href="https://keithxc.github.io/silexnib/support.html">サポート</a>
</p>

<p align="center">
  <a href="https://keithxc.github.io/silexnib/">
    <img src="../docs/assets/hero-ecosystem.png" width="100%" alt="Silex デスクトップ・iPad Pro・iPhone 17 Pro プレビュー" />
  </a>
</p>

---

## 概要

**Silex** は **macOS・Linux・Windows・Android・iPadOS・iOS** 向けの **100% ピュアネイティブ**、オフラインファーストな個人ナレッジベース兼手書きノートアプリです。

- **Electron / WebView / JS ランタイム一切不使用**：C++20・Qt 6 Widgets（macOS / Linux / Windows）、Kotlin + OpenGL ES 3.0（Android）、および UIKit + Metal + PDFKit + Network.framework（iPad / iPhone）で構成。
- **完全無料**：サブスクリプションなし、広告なし、アカウント不要、テレメトリなし。
- **オープンなファイル形式**：標準 UTF-8 Markdown（`.md`）、ポータブル添付フォルダ（`./<ノート名>.assets/`）、プレーンテキスト/コード、PDF、そして**完全公開の手書き仕様（`ILP1` / `*.snb/`）**。


---

## 実測パフォーマンス・6 プラットフォーム同期・画面プレビュー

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

## 主な機能

- **ライブプレビュー Markdown & デイリーノート**：GFM テーブル、Callout、26 以上の言語シンタックスハイライト、`[[wikilinks]]` とリネーム時のリンク自動更新。
- **紙のノート型手書き（`*.snb/` + `ILP1`）**：A5 / B5 / A4 / iPad 3:4 の固定ページ設計。iPad では Apple Pencil によるイベント駆動 Metal 描画（待機時 CPU ~0%）、iPhone では閲覧・PDF / `.xopp` 書き出しに対応。
- **サーバー不要の mTLS 1.3 LAN / Tailscale 同期**：ワンタイム QR コードで簡単ペアリング。iOS/iPadOS はアプリ専用領域（`Documents/<保管庫名>`）へ自動同期、PC はデフォルト `~/silex/<保管庫名>`＋アプリ内保管庫移動・バックグラウンド自動同期スイッチ（ペアリング後自動有効、手動切替・Nix 宣言設定対応）・大量削除保護を搭載。

## オープン手書きプロトコル（互換実装を歓迎します）

アプリ本体は無料で配布（ソース非公開）していますが、**手書きファイル形式（`ILP1` と `*.snb/`）は [CC0 1.0 パブリックドメイン](../LICENSE-SPEC) として完全公開**しています。

- 仕様書（v1.1）：[`spec/FORMAT.md`](../spec/FORMAT.md) ・ JSON Schema：[`spec/notebook.schema.json`](../spec/notebook.schema.json)
- 単一ヘッダー純 C99 `ILP1` / `*.snb/` コーデック＆CRDT マージ（`stb` 形式・依存ゼロ）：[`spec/ilp1.h`](../spec/ilp1.h) ・ [`spec/snb.h`](../spec/snb.h)
- Python 3 CLI＆リファレンスパーサー（作成・検証・マージ・SVG / `.xopp` 出力）：[`spec/ilp1_tool.py`](../spec/ilp1_tool.py)

他社ノートアプリ・変換ツールからの読み書き互換実装を歓迎します。

## ダウンロード・Homebrew・Nix バイナリ導入

- **ヘッドレス SSH 端末ビューア（`silex -cli`）**：GUI 不要・読み取り専用、マウス＆ドラッグ自動コピー（OSC 52）・十字キー操作・本棚フォルダ＆EPUB 目次・2 層グラフィック・5 言語マニュアル搭載（[`spec/CLI.md`](../spec/CLI.md)）
- **iPad / iPhone（App Store 実測 `24.1 MB`）**：[Apple App Store](https://apps.apple.com/app/silexnib/id6839505185)（掲載名 **SilexNib**・インストール後は **Silex** として表示・約 `5.5 MB` の OS ネイティブ UIKit / Metal / PDFKit 本体＋約 `18 MB` の内蔵任意 Tailscale リモート同期）
- **Android（`arm64-v8a`・Android 8.0+）**：純ネイティブ Kotlin + OpenGL ES 3.0 + C++20 + ネイティブ PDFium + 内蔵 Tailscale（S Pen 手書き・Niagara 日記インデックス・ギャラリー＆レイヤー・QR/LAN/Tailscale 同期対応）：
  - **Google Play クローズドテスト（ベータ 約 `20 MB`）**：**1)** 公開グループ **[Silex Android Testers](https://groups.google.com/g/silex-android-testers)** に参加 → **2)** **[Google Play でテスター登録して Silex をインストール](https://play.google.com/apps/testing/com.keithxc.silex)**
  - **署名済み APK 直接ダウンロード（`36.6 MB`）**：[GitHub Releases](https://github.com/keithxc/silexnib/releases/latest) から `Silex-<ver>-android-arm64.apk` を取得
- **macOS Homebrew（Apple Silicon・macOS 14+）**：`brew install --cask keithxc/tap/silex`（公証済み `Silex.app` と `silex` / `silex-syncd` CLI を一括導入）
- **macOS / Linux / Windows（`x86_64` & `ARM64`）**：[GitHub Releases](https://github.com/keithxc/silexnib/releases/latest) から内蔵 Tailscale 同梱の自己完結パッケージを配布：macOS `.dmg`（`81 MB`）/ `.zip`（`65 MB`）、Windows 10/11 ユーザーインストーラ `.exe`（x64 `28 MB`・ARM64 `31 MB`・UAC 不要）/ ポータブル `.zip`（x64 `38 MB`・ARM64 `47 MB`・ConPTY CLI & ファイアウォール 1 クリック許可対応）、Linux 汎用自己完結 `.AppImage`（x86_64 `114 MB`・aarch64 `111 MB`・`sharun` 私有 glibc 同梱で Ubuntu 22.04+ 対応）、および `glibc >= 2.39` 向け `.tar.gz`・`.pkg.tar.zst`（`62 MB` / `59 MB`）/ `.deb`・`.rpm`（`63 MB` / `61 MB`）
- **NixOS / nix-darwin / Home Manager（`x86_64-linux` / `aarch64-linux` / `aarch64-darwin`）**：`nix run github:keithxc/silexnib`（`nixosModules.silex` / `darwinModules.silex` / `homeManagerModules.silex` 対応）
- **ライセンス**：無料プロプライエタリ（[LICENSE](../LICENSE)）・サードパーティ表記（[THIRD_PARTY_LICENSES.md](../THIRD_PARTY_LICENSES.md)）
- お問い合わせ・バグ報告：[GitHub Issues](https://github.com/keithxc/silexnib/issues)
