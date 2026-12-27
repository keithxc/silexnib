<p align="center">
  <img src="../docs/assets/silexnib.svg" width="84" height="84" alt="Silex 로고" />
</p>

<h1 align="center">Silex</h1>

<p align="center">
  <strong>오프라인 로컬 Markdown, 페이지 단위 필기 노트, 서버 없는 기기 간 동기화 — 완전 무료.</strong>
</p>

<p align="center">
  <a href="../README.md">English</a> ·
  <a href="README.zh-TW.md">繁體中文（台灣）</a> ·
  <a href="README.ja.md">日本語</a> ·
  한국어 ·
  <a href="README.de.md">Deutsch</a>
</p>

<p align="center">
  <a href="https://keithxc.github.io/silexnib/"><strong>공식 웹사이트 및 다운로드</strong></a> ·
  <a href="https://github.com/keithxc/silexnib/releases">Releases</a> ·
  <a href="https://keithxc.github.io/silexnib/#dl-android">Google Play 베타 (Android)</a> ·
  <a href="https://apps.apple.com/app/silexnib/id6839505185">App Store (SilexNib)</a> ·
  <a href="../spec/FORMAT.md">오픈 필기 포맷 규격 (ILP1 / .snb)</a> ·
  <a href="https://keithxc.github.io/silexnib/privacy.html">개인정보 처리방침</a> ·
  <a href="https://keithxc.github.io/silexnib/support.html">지원 및 FAQ</a>
</p>

<p align="center">
  <a href="https://keithxc.github.io/silexnib/">
    <img src="../docs/assets/hero-ecosystem.png" width="100%" alt="Silex 데스크톱 · iPad Pro · iPhone 17 Pro 미리보기" />
  </a>
</p>

---

## 소개

**Silex**는 **macOS, Linux, Windows, Android, iPadOS, iOS**를 지원하는 **100% 네이티브** 오프라인 우선 개인 지식 관리 및 필기 노트 앱입니다.

- **Electron / WebView 없음**: 순수 C++20, Qt 6 Widgets(macOS / Linux / Windows), Kotlin + OpenGL ES 3.0(Android), UIKit + Metal + PDFKit + Network.framework(iPad / iPhone)로 제작.
- **평생 무료**: 구독 없음, 광고 없음, 계정 없음, 텔레메트리 없음.
- **데이터 소유권 보장**: 표준 UTF-8 Markdown(`.md`), 노트별 포터블 첨부 폴더(`./<노트>.assets/`), 일반 텍스트/코드, PDF, 그리고 **완전 공개된 필기 포맷(`ILP1` & `*.snb/`)**.


---

## 실측 성능 · 6플랫폼 mTLS 1.3 동기화 · 주요 화면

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

## 주요 기능

- **라이브 프리뷰 Markdown & 데일리 노트**: GFM 표, Callout, 26개 이상 언어 구문 강조, `[[위키링크]]` 및 이름 변경 시 자동 링크 갱신.
- **종이 노트 방식 필기(`*.snb/` + `ILP1`)**: A5 / B5 / A4 / iPad 3:4 고정 페이지 구성. iPad에서는 Apple Pencil 이벤트 기반 Metal 렌더링(유휴 CPU ~0%), iPhone에서는 필기 노트 읽기 전용 열람 및 벡터 PDF / `.xopp` 내보내기 지원.
- **서버 없는 mTLS 1.3 LAN / Tailscale 동기화**: 일회용 QR 코드로 간편 페어링. iOS/iPadOS는 앱 전용 저장소(`Documents/<보관함>`)에 자동 동기화되며, PC는 기본 `~/silex/<보관함>` 경로, 앱 내 보관함 위치 이동, 백그라운드 자동 동기화 스위치(페어링 시 자동 켜짐, 수동/Nix 선언적 설정 지원) 및 대량 삭제 방지 차단기를 제공합니다.

## 오픈 필기 프로토콜 — 호환 구현 환영

Silex 앱 바이너리는 무료로 배포(소스 비공개)되지만, **필기 파일 포맷(`ILP1` 및 `*.snb/`)은 [CC0 1.0 퍼블릭 도메인](../LICENSE-SPEC)으로 완전 공개**되어 있습니다.

- 포맷 명세(v1.1): [`spec/FORMAT.md`](../spec/FORMAT.md) · JSON Schema: [`spec/notebook.schema.json`](../spec/notebook.schema.json)
- 단일 헤더 순수 C99 `ILP1` / `*.snb/` 코덱 & CRDT 병합(`stb` 스타일, 의존성 없음): [`spec/ilp1.h`](../spec/ilp1.h) · [`spec/snb.h`](../spec/snb.h)
- Python 3 CLI & 참조 도구(생성·검증·병합·SVG / `.xopp` 내보내기): [`spec/ilp1_tool.py`](../spec/ilp1_tool.py)

다른 노트 앱과 변환 도구의 호환 구현을 환영합니다.

## 다운로드, Homebrew 및 Nix 바이너리 설치

- **헤드리스 SSH 터미널 뷰어(`silex -cli`)**: GUI 불필요·읽기 전용, 마우스 클릭 및 드래그 자동 복사(OSC 52)·방향키 조작·서재 폴더 및 EPUB 목차·2계층 그래픽·5개 언어 매뉴얼 지원([`spec/CLI.md`](../spec/CLI.md))
- **iPad / iPhone (App Store 실측 `24.1 MB`)**: [Apple App Store](https://apps.apple.com/app/silexnib/id6839505185)(스토어 등록명 **SilexNib**, 설치 후 **Silex**로 표시 · 약 `5.5 MB` OS 네이티브 UIKit/Metal/PDFKit 본체 + 약 `18 MB` 내장 선택형 Tailscale 원격 동기화)
- **Android (`arm64-v8a` · Android 8.0+)**: 순수 네이티브 Kotlin + OpenGL ES 3.0 + C++20 + 네이티브 PDFium + 내장 Tailscale (S Pen 필기 · Niagara 일기 색인 · 갤러리/레이어 · QR/LAN/Tailscale 동기화 지원):
  - **Google Play 비공개 테스트 (베타 약 `20 MB`)**: **1)** 공개 **[Silex Android Testers Google 그룹](https://groups.google.com/g/silex-android-testers)** 가입 → **2)** **[Google Play에서 테스터 참여 및 Silex 설치](https://play.google.com/apps/testing/com.keithxc.silex)**
  - **서명 APK 직접 다운로드 (`36.6 MB`)**: [GitHub Releases](https://github.com/keithxc/silexnib/releases/latest)에서 `Silex-<ver>-android-arm64.apk` 다운로드
- **macOS Homebrew (Apple Silicon · macOS 14+)**: `brew install --cask keithxc/tap/silex` (공증된 `Silex.app` 및 `silex` / `silex-syncd` CLI 함께 설치)
- **macOS / Linux / Windows (`x86_64` & `ARM64`)**: [GitHub Releases](https://github.com/keithxc/silexnib/releases/latest)에서 내장 Tailscale 포함 독립 패키지 제공: macOS `.dmg`(`81 MB`) / `.zip`(`65 MB`), Windows 10/11 사용자 설치 `.exe`(x64 `28 MB` · ARM64 `31 MB` · UAC 불필요) / 포터블 `.zip`(x64 `38 MB` · ARM64 `47 MB` · ConPTY CLI & 방화벽 원클릭 허용), Linux 범용 자체 포함 `.AppImage`(x86_64 `114 MB` · aarch64 `111 MB` · `sharun` 내장 glibc로 Ubuntu 22.04+ 지원), 및 `glibc >= 2.39`용 `.tar.gz`·`.pkg.tar.zst`(`62 MB` / `59 MB`) / `.deb`·`.rpm`(`63 MB` / `61 MB`)
- **NixOS / nix-darwin / Home Manager (`x86_64-linux` / `aarch64-linux` / `aarch64-darwin`)**: `nix run github:keithxc/silexnib` (`nixosModules.silex`, `darwinModules.silex`, `homeManagerModules.silex` 지원)
- **라이선스**: 무료 독점 바이너리([LICENSE](../LICENSE)) 및 서드파티 고지([THIRD_PARTY_LICENSES.md](../THIRD_PARTY_LICENSES.md))
- 버그 제보 및 제안: [GitHub Issues](https://github.com/keithxc/silexnib/issues)
