# KINGBALL1

[![C++17](https://img.shields.io/badge/C%2B%2B-17-blue)](CMakeLists.txt)
[![CMake](https://img.shields.io/badge/CMake-3.14%2B-blue)](CMakeLists.txt)
[![License](https://img.shields.io/badge/License-Apache--2.0-blue)](LICENSE)
[![Platforms](https://img.shields.io/badge/platforms-Linux%20%7C%20macOS%20%7C%20Windows-black)](README.md)

![KINGBALL1 main menu](screenshots/01-main-menu.png)

**KINGBALL1** is a fully featured, open-source football (soccer) game — a 3D
match engine, tactical AI, and deep league/career management modes — renamed
and republished from the
[League-Soccer](https://github.com/awest813/League-Soccer) project, itself
rebuilt from the discontinued
[GameplayFootball](https://github.com/BazkieBumpercar/GameplayFootball)
project and the modernised libraries of
[Google Research Football](https://github.com/google-research/football).

> **tl;dr** — a modern, playable football game: jump into a quick match, run a
> full league season, or build a multi-season career as owner, coach, or
> player. Builds on Linux, macOS, and Windows; a ready-to-run Windows build
> ships in [`dist-windows/`](dist-windows/).

---

## Screenshots

| | |
|---|---|
| ![Main menu](screenshots/01-main-menu.png) | ![In-match gameplay](screenshots/02-gameplay.png) |
| **Main menu** — Quick Match, League, Career, Settings | **In-match** — live 3D play with radar and stamina bars |
| ![Match options](screenshots/03-match-options.png) | ![Settings](screenshots/04-settings.png) |
| **Match options** — difficulty and match length | **Settings** — gameplay, controller, graphics, audio, language |
| ![League setup](screenshots/05-league-setup.png) | ![Stadium](screenshots/06-stadium.png) |
| **League mode** — start a new league your way | **Stadium tunnel** — pre-match atmosphere |

---

## Highlights

- **⚽ 3D match engine** — 22 players, custom ball physics (spin, bounce,
  wind), a tactical AI referee, and full-time simulation with offside, fouls,
  set pieces, and statistics.
- **🧠 Real football AI** — zone pressure and counter-attack tactics,
  per-player roles, velocity/stamina state machine, dynamic team controllers.
- **🛠️ Deep management modes** — run a club as Owner/GM or Coach across
  transfer markets, contracts, drafts, scouting, youth academies, staff,
  facilities, and press conferences.
- **🎮 Keyboard + gamepad** — remappable controls for up to two players, with
  gamepad calibration and mapping.
- **🔁 Replay system & 📊 live statistics** — shots, possession, pass
  accuracy, and more, persisted via SQLite across seasons.
- **🌍 6 languages** — English, Arabic, Spanish, French, German, Portuguese.
- **🗄️ SQLite persistence** — matches, leagues, and careers save across
  sessions and seasons.

## Game Modes

| Mode | What you do |
|------|-------------|
| **Quick Match** | Pick two teams and play a full match now. |
| **League** | Compete across a season — calendar, standings, inbox, transfers, contracts, custom leagues. |
| **Career (Owner/GM)** | Recruitment, contracts, finances, staff, sponsors, stadium upgrades. |
| **Career (Coach)** | Tactics, lineups, training, and matchday decisions. |
| **Career (Player)** | Develop a footballer through individual training. |

All careers persist across seasons: promote academy talent, scout hidden
gems, trade in the market and draft, and watch morale and chemistry shape
on-pitch performance.

---

## Play it now (Windows, prebuilt)

A ready-to-run Windows build is included — no compilation needed:

```powershell
cd dist-windows
.\KINGBALL1.exe
```

The executable, its DLLs, media, databases, and locale files already sit
side by side in `dist-windows/`, so it launches as-is.

## Build from source

### Windows (one command)

Prerequisites: Visual Studio 2022 (*Desktop development with C++*), Git,
CMake in `PATH`. The script bootstraps [vcpkg](https://github.com/microsoft/vcpkg),
installs dependencies from `vcpkg.json`, builds (Release), then launches:

```powershell
Set-ExecutionPolicy -Scope Process -ExecutionPolicy Bypass   # first run only
.\build.ps1     # bootstrap deps + build
.\run.ps1       # launch
```

### Linux

```bash
./build.sh      # installs distro deps automatically + builds
./run.sh        # launches the game
```

### macOS

```bash
./build.sh      # Homebrew deps + build
./run.sh        # launches the game
```

Manual CMake builds and Docker/NixOS instructions are in the upstream
documentation mirrored in this repo (`ARCHITECTURE.md`, `Dockerfile`,
`shell.nix`, `scripts/`).

## Controls (defaults)

Menus: arrow keys to navigate, **Enter** to confirm, **Escape** to go back,
**F12** to quit. In-game (keyboard / gamepad):

| Action | Keyboard | Gamepad |
|--------|----------|---------|
| Move player | Arrow keys | Left stick |
| Short pass / Press carrier | **S** | **A** |
| High pass or cross / Sliding tackle | **A** | **B** |
| Through pass / Keeper rush | **W** | **Y** |
| Shoot / Team pressure | **D** | **X** |
| Switch player | **Q** | **LB** |
| Sprint | **E** | **RB** |
| Slow dribble | **C** | **RT** |
| Pause | **Escape** | **Start** |

Everything is remappable under **Settings > Controllers**.

## Project structure

```
KINGBALL1/
├── src/              # C++17 source (engine, match sim, menus, league, career)
├── data/             # Runtime assets: media, databases, locale files, smoke configs
├── tests/            # Google Test suites + visual smoke scripts
├── scripts/          # Setup / packaging helpers (Linux, macOS, Windows)
├── dist-windows/     # Prebuilt Windows game (KINGBALL1.exe + DLLs + assets)
├── screenshots/      # Screenshots shown above
├── build.ps1 / build.sh
└── CMakeLists.txt
```

## Credits & License

KINGBALL1 is a renamed republication of the open-source football lineage:

- **[League-Soccer](https://github.com/awest813/League-Soccer)** — the
  codebase this release is built from.
- **[Bastiaan Konings Schuiling](http://www.properlydecent.com/)** — original
  author of GameplayFootball.
- **[Google Research Football](https://github.com/google-research/football)**
  — library modernisation and CMake improvements.
- **All community contributors** to the projects above.

Licensed under the **[Apache License 2.0](LICENSE)**, as the original
project. Original GameplayFootball code by Bastiaan Konings Schuiling,
built upon the Google Research Football modernisation and years of
open-source community contributions. Renaming and branding changes for
KINGBALL1 are applied on top of that codebase.

---
---

# KINGBALL1 — النسخة العربية

![القائمة الرئيسية](screenshots/01-main-menu.png)

**KINGBALL1** هي لعبة كرة قدم ثلاثية الأبعاد مفتوحة المصدر كاملة الميزات:
محرك مباريات ثلاثي الأبعاد، وذكاء اصطناعي تكتيكي، وأنماط إدارة عميقة
(دوري ومسيرة احترافية). أُعيدت تسميتها ونشرها من مشروع
[League-Soccer](https://github.com/awest813/League-Soccer) المشتق بدوره من
[GameplayFootball](https://github.com/BazkieBumpercar/GameplayFootball) وتحديثات
[Google Research Football](https://github.com/google-research/football).

## لقطات الشاشة

| | |
|---|---|
| ![القائمة الرئيسية](screenshots/01-main-menu.png) | ![أثناء المباراة](screenshots/02-gameplay.png) |
| **القائمة الرئيسية** — مباراة سريعة، دوري، مسيرة، إعدادات | **أثناء المباراة** — لعب ثلاثي الأبعاد مباشر مع رادار الملعب |
| ![خيارات المباراة](screenshots/03-match-options.png) | ![الإعدادات](screenshots/04-settings.png) |
| **خيارات المباراة** — الصعوبة ومدة المباراة | **الإعدادات** — أسلوب اللعب، اليد، الرسومات، الصوت، اللغة |
| ![إعداد الدوري](screenshots/05-league-setup.png) | ![الملعب](screenshots/06-stadium.png) |
| **وضع الدوري** — ابدأ دوريك الجديد كما تشاء | **نفق الملعب** — أجواء ما قبل المباراة |

## أوضاع اللعب

| النمط | ماذا تفعل |
|------|-----------|
| **مباراة سريعة** | اختر فريقين والعب مباراة كاملة فورًا. |
| **الدوري** | نافس عبر موسم كامل: تقويم، ترتيب، بريد، انتقالات، عقود، دوريات مخصصة. |
| **المسيرة (مالك/مدير عام)** | تعاقدات، عقود، مالية، طاقم، رعاة، تطوير الملعب. |
| **المسيرة (مدرب)** | تكتيكات، تشكيلات، تدريبات، وقرارات يوم المباراة. |
| **المسيرة (لاعب)** | طوّر لاعب كرة قدم عبر تدريبات فردية. |

تُحفظ تقدم المسيرة عبر المواسم في قاعدة بيانات SQLite، مع سوق انتقالات
وذكاء اصطناعي للعروض، ومسودة سنوية، وكشافة، وأكاديمية شباب.

## التشغيل فورًا (ويندوز — النسخة الجاهزة)

توجد نسخة ويندوز جاهزة لا تحتاج إلى أي بناء:

```powershell
cd dist-windows
.\KINGBALL1.exe
```

الملف التنفيذي وملفات DLL والوسائط وقواعد البيانات والترجمات موجودة
جنبًا إلى جنب داخل مجلد `dist-windows`، فيعمل كما هو مباشرة.

## البناء من المصدر

**ويندوز** (تحتاج Visual Studio 2022 ‏— *Desktop development with C++* — وGit وCMake):

```powershell
Set-ExecutionPolicy -Scope Process -ExecutionPolicy Bypass   # أول مرة فقط
.\build.ps1     # يجهّز الاعتماديات ويبني النسخة
.\run.ps1       # يشغّل اللعبة
```

**لينكس:**

```bash
./build.sh      # يثبّت الاعتماديات تلقائيًا ويبني
./run.sh        # يشغّل اللعبة
```

**ماك:**

```bash
./build.sh      # عبر Homebrew ثم البناء
./run.sh        # يشغّل اللعبة
```

## التحكم (الافتراضي)

القوائم: الأسهم للتنقل، **Enter** للتأكيد، **Escape** للرجوع، و**F12**
للخروج. أثناء المباراة: الأسهم للحركة، **S** للتمرير القصير، **A** للتمرير
الطويل/العرضية، **W** للتمريرة البينية، **D** للتسديد، **Q** لتبديل اللاعب،
**E** للسرعة، **C** للمراوغة البطيئة، و**Escape** للإيقاف المؤقت.
يمكن إعادة تعيين كل الأزرار من **Settings > Controllers**.

## الترخيص وحقوق المصنعين الأصليين

KINGBALL1 نسخة مُعاد تسميتها ونشرها من سلسلة مشاريع مفتوحة المصدر،
مع حفظ حقوق أصحابها الأصليين:

- **[League-Soccer](https://github.com/awest813/League-Soccer)** — الكود الذي بُنيت عليه هذه النسخة.
- **[Bastiaan Konings Schuiling](http://www.properlydecent.com/)** — مؤلف GameplayFootball الأصلي.
- **[Google Research Football](https://github.com/google-research/football)** — تحديث المكتبات ونظام البناء.
- **جميع المساهمين** في المشاريع المذكورة أعلاه.

اللعبة مرخّصة بموجب **[Apache License 2.0](LICENSE)** كما المشروع الأصلي،
وتغييرات الاسم والهوية البصرية لـ KINGBALL1 مطبّقة فوق ذلك الكود.
