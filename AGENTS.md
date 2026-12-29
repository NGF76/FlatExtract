# AGENTS.md

FlatExtract is a Qt5 / C++17 desktop GUI (no CLI) for extracting ZIP/TAR archives and game disc images (PS2 ISO 9660, PS3 UDF, GameCube, Xbox/Xbox 360).

## Build and run

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build -j"$(nproc)"
QT_QPA_PLATFORM=offscreen timeout 5 ./build/FlatExtract
```

There is no automated test suite or CI. The offscreen launch is the smoke test: exit code `124` means the app stayed running; a crash or Qt error is a failure. Package builds (`./package.sh`) are the end-to-end check.

Arch/CachyOS dependencies:

```bash
sudo pacman -S --needed base-devel cmake ninja pkgconf qt5-base \
    qt5-tools libarchive libcdio radare2 hicolor-icon-theme
paru -S --needed quazip-qt5
```

`quazip-qt5` is AUR-only. Its upstream tests fail against zlib-ng on CachyOS, so build it with tests skipped (`paru -S --nocheck quazip-qt5`, or `makepkg -f --nocheck`). Debian/Ubuntu/Mint package names are listed in `packaging/README.md`.

## Cross-distribution traps

- **Qt5 is intentional.** CMake forces Qt5 with `find_package(QT NAMES Qt5 ...)`. Do not enable Qt6-only APIs. In Qt Creator use a Qt5 kit (`/usr/bin/qmake-qt5`), not the default `qmake6`.
- **QuaZip has two layouts.** Arch's `quazip-qt5` 1.5 provides `find_package(QuaZip-Qt5)` / `QuaZip::QuaZip`; Debian/Ubuntu/Mint ship 0.9.x, found via pkg-config `quazip` with headers in `quazip5/`. `tool.cpp` deliberately uses unqualified includes (`<JlCompress.h>`, `<quazip.h>`, ...); do not change them to `quazip/` or `quazip5/`.
- **libcdio / libcdio++ / libiso9660 / radare2 are optional.** The current source does not call them; CMake links them only when found. Do not make them hard requirements again.
- **libudfread is runtime-loaded**, not linked (see `UdfApi` in `gameiso.cpp`). Keep it optional. The loader probes `libudfread.so` plus `.so.0`–`.so.9`, covering the `.so.3` soname used by 1.2.x. Only PS3 UDF extraction needs it (`libudfread0` on Debian, `libudfread-git` on Arch/CachyOS).

## Translations

- `src/languagemanager.cpp` installs the Qt translators, remembers the choice under the `Language` key in `QSettings("NGF76", "FlatExtract")`, and switches the layout direction for Arabic.
- The settings dialog previews a language without persisting it; Cancel restores the previous language.
- Source catalogs live in `translations/flatextract_*.ts`. CMake needs Qt5 `LinguistTools` (`lrelease`): Arch package `qt5-tools`, Debian/Ubuntu/Mint `qttools5-dev` + `qttools5-dev-tools`.
- After adding or changing UI strings, regenerate the catalogs with:
  ```bash
  lupdate-qt5 src/*.cpp src/*.h src/*.ui -ts translations/flatextract_ar.ts
  ```
  then run `lrelease-qt5` / rebuild. Do not hand-edit `build/*.qm`.
- `QApplication::setLayoutDirection()` is global, so RTL is applied at startup from the saved language before `MainWindow` is constructed.

## Packaging

- `./package.sh` auto-detects the distribution: `--arch` builds a pacman package via `makepkg`; `--deb` builds a `.deb` via CPack; `--install` installs it; `-j N` sets jobs. Artifacts land in `dist/` (ignored by git).
- The version source of truth is `project(FlatExtract VERSION ...)` in `CMakeLists.txt`. `package.sh` parses it and rewrites `pkgver` in a temporary PKGBUILD.
- Regenerate `.SRCINFO` after PKGBUILD changes:
  ```bash
  (cd packaging/arch && makepkg --printsrcinfo -p PKGBUILD > .SRCINFO)
  ```
- `sha256sums=('SKIP')` in `packaging/arch/PKGBUILD` is intentional: `package.sh` generates a local source tarball from the working tree.
- Build the `.deb` on a Debian-family machine; CPack needs `dpkg`/`dpkg-shlibdeps` for dependency calculation.

## Project layout

- `src/` — C++ sources, headers, Qt Designer `.ui` files, and `src/UtilityXex/genrated.h`.
- `assets/` — Qt resource files (`.qrc`), QSS themes, icons, fonts, and the Linux desktop entry.
- `translations/` — Qt Linguist source catalogs.
- `packaging/` — container packaging recipe (`arch/`) and legacy AppImage tooling (`appimage/`).
- Root — build/package entry points and project documentation (`CMakeLists.txt`, `package.sh`, `README.md`, `AGENTS.md`, licenses).

## Code map

- `src/main.cpp` sets up fonts/theme, initializes `LanguageManager`, then opens `MainWindow` (`src/mainwindow.cpp`, `src/mainwindow.ui`).
- `src/settingsdialog.cpp` / `src/settingsdialog.ui` hold the Appearance, Language, Behavior, and Extraction settings; `src/languagemanager.cpp` loads the `.qm` catalogs and applies right-to-left layout.
- `src/mainwindow.cpp` lists archive contents on selection; `src/extractthread.cpp` runs extraction off the GUI thread and dispatches by extension.
- ZIP → `src/tool.cpp` (QuaZip). TAR → `src/tarextract.cpp` (libarchive). `.iso`/`.gcm` → `src/isotool.cpp`/`src/gameiso.cpp` format detection, then `src/gameiso.cpp`, `src/xboxog_iso.cpp`, `src/iso_reader.h`, `src/stfs_reader.h`, `src/xex_parser.h`.
- Both `assets/resource.qrc` (almost empty) and `assets/resources.qrc` (real assets, QSS themes, fonts) are compiled; do not delete either.
- `src/UtilityXex/genrated.h` is a generated XEX header included via the `src/UtilityXex` include dir. `src/genrate.cpp` is a stub; both are in the build.
- Many comments are in Arabic alongside English. Preserve them; do not mass-translate or reformat.

## Repository gotchas

- **Nested `FlatExtract/` is a separate git checkout**, tracked as a gitlink (mode `160000`) with no `.gitmodules`. Do not edit or build inside it; its `FlatExtract/build/Desktop-Debug` cache is stale and unrelated.
- **Most files are currently mode `0755` on disk while the index expects `0644`** (`git status` reports ~147 mode-only changes). Stage explicit paths (`git add path`). Never use `git add -A` or `git commit -a` unless you intend to commit permission churn for the whole tree.
- `build/`, `dist/`, `release-artifacts/`, `_CPack_Packages/`, and `*.AppImage` are ignored. `packaging/appimage/FlatExtract.AppDir/` and the `packaging/appimage/` `appimagetool`/`linuxdeployqt` AppImages are tracked prebuilt artifacts; do not regenerate or commit them accidentally.
- `CMakeLists.txt.user` and `.qtcreator/` are local IDE state. Do not commit or rely on them.
