#!/usr/bin/env bash
# ============================================================
# FlatExtract packaging helper
#
# Builds a native package for the current distribution:
#   - Debian / Ubuntu / Linux Mint  -> .deb via CPack
#   - Arch Linux / CachyOS          -> .pkg.tar.zst via makepkg
#
# Usage: ./package.sh [--auto|--deb|--arch] [--install] [-j N]
# ============================================================
set -euo pipefail

ROOT_DIR="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)"
DIST_DIR="$ROOT_DIR/dist"
BUILD_ROOT="$ROOT_DIR/build/package"
PKG_TYPE="auto"
DO_INSTALL=0
JOBS="${JOBS:-$(nproc 2>/dev/null || echo 2)}"

log()  { printf '\033[1;34m==>\033[0m %s\n' "$*"; }
warn() { printf '\033[1;33mwarning:\033[0m %s\n' "$*" >&2; }
die()  { printf '\033[1;31merror:\033[0m %s\n' "$*" >&2; exit 1; }

usage() {
    cat <<EOF
Usage: ./package.sh [options]

Build a FlatExtract package for the current distribution.

Options:
  --auto            Detect the distribution (default)
  --arch, --pacman  Build an Arch/CachyOS pacman package (.pkg.tar.zst)
  --deb, --debian   Build a Debian/Ubuntu/Mint package (.deb)
  --install         Install the generated package (uses sudo)
  -j, --jobs N      Parallel build jobs (default: nproc)
  -h, --help        Show this help

Outputs are written to: $DIST_DIR
EOF
}

while [[ $# -gt 0 ]]; do
    case "$1" in
        --auto)          PKG_TYPE="auto" ;;
        --arch|--pacman) PKG_TYPE="arch" ;;
        --deb|--debian)  PKG_TYPE="deb" ;;
        --install)       DO_INSTALL=1 ;;
        -j|--jobs)       JOBS="${2:?missing value for $1}"; shift ;;
        -h|--help)       usage; exit 0 ;;
        *)               die "unknown option: $1 (try --help)" ;;
    esac
    shift
done

VERSION="$(sed -nE 's/^project\(FlatExtract VERSION ([^ ]+).*/\1/p' "$ROOT_DIR/CMakeLists.txt" | head -n1)"
[[ -n "$VERSION" ]] || die "could not determine the project version from CMakeLists.txt"

detect_pkg_type() {
    local id="" like=""
    if [[ -r /etc/os-release ]]; then
        # shellcheck disable=SC1091
        . /etc/os-release
        id="${ID:-}"
        like="${ID_LIKE:-}"
    fi
    case " $id $like " in
        *arch*)             echo arch ;;
        *debian*|*ubuntu*)  echo deb ;;
        *)                  echo unknown ;;
    esac
}

if [[ "$PKG_TYPE" == "auto" ]]; then
    PKG_TYPE="$(detect_pkg_type)"
    [[ "$PKG_TYPE" != "unknown" ]] || \
        die "unsupported distribution; use --deb or --arch"
fi

require() {
    command -v "$1" >/dev/null 2>&1 || die "$2"
}

deb_prereqs() {
    cat <<EOF
Install the Debian/Ubuntu/Mint build dependencies first:

  sudo apt install build-essential cmake ninja-build pkg-config dpkg-dev file \\
      qtbase5-dev qttools5-dev qttools5-dev-tools libquazip1-qt5-dev \\
      zlib1g-dev libarchive-dev libcdio-dev libcdio++-dev libiso9660-dev

On older releases (Debian 12, Ubuntu 22.04, Mint 21) QuaZip 0.9 is still
packaged as libquazip5-dev instead of libquazip1-qt5-dev.
EOF
}

create_source_tarball() {
    local out="$1"
    log "Creating source archive: $(basename "$out")"
    tar \
        --transform "s,^\./,FlatExtract-$VERSION/," \
        --exclude='./.git' \
        --exclude='./.git/*' \
        --exclude='./.agents' \
        --exclude='./.agents/*' \
        --exclude='./.qtcreator' \
        --exclude='./.qtcreator/*' \
        --exclude='./build' \
        --exclude='./build/*' \
        --exclude='./dist' \
        --exclude='./dist/*' \
        --exclude='./packaging' \
        --exclude='./packaging/*' \
        --exclude='./release-artifacts' \
        --exclude='./release-artifacts/*' \
        --exclude='./FlatExtract' \
        --exclude='./FlatExtract/*' \
        --exclude='./FlatExtract.AppDir' \
        --exclude='./FlatExtract.AppDir/*' \
        --exclude='./CMakeLists.txt.user' \
        --exclude='./_CPack_Packages' \
        --exclude='./_CPack_Packages/*' \
        --exclude='*.AppImage' \
        -czf "$out" -C "$ROOT_DIR" .
}

build_deb() {
    log "Building Debian package for FlatExtract $VERSION"
    require cmake "cmake is required; run with --help to see apt prerequisites"
    require cpack "cpack is required (part of cmake)"
    require dpkg "dpkg is required; install dpkg-dev"
    require dpkg-deb "dpkg-deb is required; install dpkg-dev"
    require dpkg-shlibdeps "dpkg-shlibdeps is required; install dpkg-dev"

    local bdir="$BUILD_ROOT/deb"
    rm -rf "$bdir"

    local gen=()
    if command -v ninja >/dev/null 2>&1; then
        gen=(-G Ninja)
    fi

    cmake -S "$ROOT_DIR" -B "$bdir" "${gen[@]}" \
        -DCMAKE_BUILD_TYPE=Release \
        -DCMAKE_INSTALL_PREFIX=/usr
    cmake --build "$bdir" --parallel "$JOBS"
    ( cd "$bdir" && cpack -G DEB )

    local deb
    deb="$(find "$bdir" -maxdepth 1 -type f -name '*.deb' -print -quit)"
    [[ -n "$deb" ]] || die "CPack did not produce a .deb file"
    cp -v "$deb" "$DIST_DIR/"
}

build_arch() {
    log "Building Arch/CachyOS package for FlatExtract $VERSION"
    require makepkg "makepkg is required; install base-devel"
    require fakeroot "fakeroot is required; install base-devel"
    [[ -f "$ROOT_DIR/packaging/arch/PKGBUILD" ]] || \
        die "missing packaging/arch/PKGBUILD"

    local adir="$BUILD_ROOT/arch"
    rm -rf "$adir"
    mkdir -p "$adir"

    create_source_tarball "$adir/FlatExtract-$VERSION.tar.gz"
    sed "s/^pkgver=.*/pkgver=$VERSION/" \
        "$ROOT_DIR/packaging/arch/PKGBUILD" > "$adir/PKGBUILD"

    ( cd "$adir" && makepkg -f --noconfirm )

    local pkg
    pkg="$(find "$adir" -maxdepth 1 -type f -name '*.pkg.tar.zst' -print -quit)"
    [[ -n "$pkg" ]] || die "makepkg did not produce a package"
    cp -v "$pkg" "$DIST_DIR/"
}

install_package() {
    local file=""
    case "$PKG_TYPE" in
        deb)
            file="$(find "$DIST_DIR" -maxdepth 1 -type f -name 'FlatExtract-*.deb' \
                    -printf '%T@ %p\n' | sort -n | tail -n1 | cut -d' ' -f2-)"
            [[ -n "$file" ]] || die "no .deb found in $DIST_DIR"
            log "Installing $(basename "$file")"
            sudo apt install -y "$file"
            ;;
        arch)
            file="$(find "$DIST_DIR" -maxdepth 1 -type f -name 'flatextract-*.pkg.tar.zst' \
                    -printf '%T@ %p\n' | sort -n | tail -n1 | cut -d' ' -f2-)"
            [[ -n "$file" ]] || die "no pacman package found in $DIST_DIR"
            log "Installing $(basename "$file")"
            sudo pacman -U --needed "$file"
            ;;
    esac
}

mkdir -p "$DIST_DIR"

case "$PKG_TYPE" in
    deb)
        if ! command -v dpkg >/dev/null 2>&1 || \
           ! command -v dpkg-shlibdeps >/dev/null 2>&1; then
            deb_prereqs
            die "dpkg/dpkg-shlibdeps are missing"
        fi
        build_deb
        ;;
    arch)
        build_arch
        ;;
    *)
        die "unsupported package type: $PKG_TYPE"
        ;;
esac

if (( DO_INSTALL )); then
    install_package
fi

log "Done. Package artifacts:"
ls -lh "$DIST_DIR"
