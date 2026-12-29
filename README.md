# FlatExtract v1.6.0

FlatExtract is a simple and powerful desktop application written in C++ using the Qt framework. It is designed to easily and quickly extract files from compressed archives and game disc images. The application is aimed at Linux users who are looking for a lightweight and user-friendly graphical tool for managing compressed files.

---

## Project Layout

```text
.
├── CMakeLists.txt       # Build configuration and install rules
├── package.sh           # Native package builder (Arch and Debian families)
├── src/                 # C++ sources, headers, UI forms, generated XEX header
├── assets/              # Qt resources, styles, icons, fonts, desktop entry
├── translations/        # Qt Linguist translation sources (.ts)
├── packaging/           # Arch recipe and legacy AppImage tooling
├── LICENSE
├── NOTICE
├── README.md
├── AGENTS.md
└── SECURITY.md
```

---

## What's New in v1.6.0

FlatExtract v1.6.0 improves PlayStation 3 extraction and adds USB source-file selection.

### Archive selection and PS3 extraction

- The Archive card now has an external-storage button that lists mounted USB drives, SD cards, and external disks so an archive or disc image can be selected from them (including read-only volumes).
- PlayStation 3 UDF extraction opens and scans the image once instead of twice, streams files with 4 MiB buffers, and shows per-file byte progress in the status bar while large game files are copied.

## What's New in v1.5.0

FlatExtract v1.5.0 brings a multilingual interface and a redesigned settings window.

### Languages and settings

- Redesigned settings window grouped into Appearance, Language, Behavior, and Extraction cards.
- Interface languages: English, Arabic (automatic right-to-left layout), German, Spanish, French, Russian, and Turkish.
- The language can follow the system locale or be selected manually; changes preview instantly.
- Translations are compiled from `translations/flatextract_*.ts` at build time and installed to `share/flatextract/translations`.
- Localized desktop entry (comments and keywords) for the supported languages.

## What's New in v1.4.0

FlatExtract v1.4.0 makes it easy to extract directly to a USB drive, SD card, or other external storage device.

### External storage destinations

- A new drive button next to **Browse** lists mounted USB drives, SD cards, and external disks, including their free space.
- Selecting a volume sets it as the extraction destination.
- Mounted external volumes are also available in the sidebar of the **Choose a Destination** dialog.
- The destination dialog starts in the current destination folder.
- A destination chosen manually is preserved when another archive is selected.

## What's New in v1.3.1

FlatExtract v1.3.1 is a UI fix release for the file picker.

### Fixed

- File and folder names are now readable in the open-file dialog when the dark theme is active.
- File dialogs consistently follow the selected theme, including list, icon, and detail views, column headers, path and file-type combo boxes, and navigation buttons.
- The light theme now styles file dialogs consistently as well.

### Packaging

- Updated AppImage and `.deb` packages to version 1.3.1.

## What's New in v1.3.0

FlatExtract v1.3.0 adds native extraction support for PlayStation 2, PlayStation 3, and GameCube disc images, alongside the existing ZIP, TAR, and Xbox support.

### PlayStation 2 (ISO 9660)

- Extract PS2 `.iso` images directly, including nested folders, empty files, and large game assets.
- Files are streamed to disk instead of being loaded into memory all at once.
- Unsafe paths are rejected during listing and extraction.

### PlayStation 3 (UDF 2.50)

- Extract PS3 `.iso` images using the `libudfread` UDF reader.
- Automatic fallback to ISO 9660 for hybrid UDF bridge discs when the UDF layout cannot be read.
- Per-file progress reporting while large game files are extracted.

### GameCube (ISO / GCM)

- Extract GameCube `.iso` and `.gcm` images using a built-in FST reader.
- Supports nested folders and Shift-JIS file names.
- Validates file bounds and rejects unsafe paths.

### Reliability and UI

- Refreshed interface with dark and light themes.
- Display archive file counts, original sizes, and total extracted size.
- Show cleaner file names in the file list.
- Improved status messages and per-file extraction progress.

### Packaging

- The AppImage bundles Qt, libarchive, and `libudfread` so PS3 images work out of the box.
- The `.deb` package (Debian/Ubuntu/Linux Mint) and the pacman package (Arch/CachyOS) install the application, desktop entry, and 512×512 icon.
- `package.sh` builds the native package for the current distribution and writes it to `dist/`.

### Previous release highlights (v1.2.0)

- Native TAR extraction with libarchive, including permissions, timestamps, symlinks, and hardlinks.
- Original Xbox (OG Xbox) ISO extraction with XBE metadata support.
- Xbox 360 ISO and XEX support.

> **Compatibility note:** The bundled 7-Zip tool has been removed. 7z and RAR archives are no longer supported. Supported archive formats are ZIP and the TAR family listed below.

## Supported Formats

| Type | Formats |
| --- | --- |
| Archives | ZIP, TAR, TGZ, TAR.GZ, TBZ, TAR.BZ, TBZ2, TAR.BZ2, TAR.XZ |
| Disc images | PlayStation 2 ISO (ISO 9660), PlayStation 3 ISO (UDF 2.50), GameCube ISO/GCM, Xbox 360 ISO, OG Xbox ISO |

> **PlayStation 3 note:** UDF extraction uses `libudfread`, which FlatExtract loads automatically when present. The AppImage bundles it, and the `.deb` package recommends `libudfread0`. When building from source, install `libudfread0` on Debian/Ubuntu/Mint or `libudfread-git` (AUR) on Arch/CachyOS. PS3 images are the only format that needs it.

## Destination and External Storage

- Choose any writable folder as the extraction destination, or type a path directly.
- Use the drive button next to **Browse** to select a mounted USB drive, SD card, or external disk. The menu shows each volume's free space and sets the destination to its mount point.
- Mounted external volumes also appear in the sidebar of the **Choose a Destination** dialog.
- The destination field can be edited after choosing a volume, so you can extract into a subfolder such as `USB STICK/Games`.


---

Developer By NGF76

Developed by **NGF76**. This application is completely free and open source. See the `LICENSE` file for more details.

GitHub: https://github.com/NGF76


---
## Installation and Usage (AppImage)

### Running the Application Directly (AppImage)

The AppImage is portable and includes the required Qt and runtime libraries.

1. Download the latest `FlatExtract-x86_64.AppImage` from the [Releases page](https://github.com/NGF76/FlatExtract/releases).

2. Make it executable and run it:
   ```bash
   chmod +x FlatExtract-x86_64.AppImage
   ./FlatExtract-x86_64.AppImage
   ```

## Installation and Usage (.DEB)

### Or: DEB Package (Recommended for Debian/Ubuntu/Linux Mint)

1. Download the latest `FlatExtract-1.6.0-Linux-x86_64.deb` from the [Releases page](https://github.com/NGF76/FlatExtract/releases), or build it locally with `./package.sh --deb`.

2. Install it using:
   ```bash
   sudo apt install ./FlatExtract-1.6.0-Linux-x86_64.deb
   ```

The release `.deb` targets Debian 13 (trixie), Ubuntu 24.04 and newer, and
Linux Mint 22 and newer. On older releases (Debian 12, Ubuntu 22.04, Mint 21)
build the package locally with `./package.sh --deb` so it uses that
distribution's QuaZip and Qt5 packages.

## Installation and Usage (Arch Linux / CachyOS)

The repository includes a `PKGBUILD` and a packaging script. Build and
install the pacman package locally:

```bash
./package.sh --arch
sudo pacman -U dist/flatextract-*.pkg.tar.zst
```

`libudfread` is optional and only needed for PlayStation 3 UDF images:

```bash
paru -S --needed libudfread-git
```

See [`packaging/README.md`](packaging/README.md) for the full list of
build dependencies and for building the `.deb` package on
Debian/Ubuntu/Linux Mint.

----

## Disclaimer

This software is provided "AS IS", without warranty of any kind, express or implied, including but not limited to the warranties of merchantability, fitness for a particular purpose, and noninfringement.

In no event shall the developer be liable for any claim, damages, or other liability, whether in an action of contract, tort, or otherwise, arising from, out of, or in connection with the software or the use or other dealings in the software.

The user is responsible for ensuring that their use of archives and files complies with all applicable local and international laws.



This application uses the QuaZIP library, licensed under GNU LGPL.
This application uses the libarchive library, licensed under the BSD 2-Clause License.
This application uses the libcdio / libiso9660 library, licensed under GNU GPL / LGPL.
This application uses the Qt framework, licensed under GNU LGPL.

The user is responsible for ensuring that their use of archives and files complies with all applicable local and international laws.

---

IMPORTANT NOTE !!!!!!!

## Libraries Used

This product includes software developed by the following open-source projects:

1. Qt Framework
   - License: GNU Lesser General Public License (LGPL) v2.1 or v3
   - Source: https://www.qt.io

2. QuaZIP / QuaZIP5
   - License: GNU Lesser General Public License (LGPL) v2.1+
   - Source: https://quazip.sourceforge.net

3. zlib (ZIP compression library)
   - License: zlib/libpng License
   - Source: https://zlib.net

4. libcdio
   - License: GNU General Public License (GPL) v2+ or LGPL v2.1+
   - Source: https://www.gnu.org/software/libcdio

5. libcdio++ (CDIOPP)
   - License: GNU General Public License (GPL) v2+ or LGPL v2.1+
   - Source: https://www.gnu.org/software/libcdio

6. libiso9660
   - License: GNU General Public License (GPL) v2+ or LGPL v2.1+
   - Source: https://www.gnu.org/software/libcdio (part of libcdio project)

7. Radare2 (R2)
   - License: GNU Lesser General Public License (LGPL) v3
   - Source: https://www.radare.org

8. libarchive
   - License: BSD 2-Clause License
   - Source: https://www.libarchive.org

9. libudfread
   - License: GNU Lesser General Public License (LGPL) v2.1+
   - Source: https://www.videolan.org/developers/libudfread.html
---

### License Compliance

FlatExtract is licensed under the **MIT License**.  
However, it uses libraries under other open-source licenses (LGPL, GPL).  
These libraries are dynamically linked and can be replaced by the user, in compliance with their respective licenses.

For more details, see the `LICENSE` file and the individual library licenses.
