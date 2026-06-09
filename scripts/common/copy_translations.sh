#!/bin/bash

set -e

if [ $# -lt 1 ]; then
    echo "Usage: $0 <target-translations-dir> [install-or-build-root]"
    exit 1
fi

TARGET_TRANSLATIONS_DIR="$1"
SOURCE_ROOT="${2:-}"
SCRIPT_DIR="$(dirname "$(realpath "$0")")"
REPO_ROOT="$(realpath "$SCRIPT_DIR/../..")"
MESHLAB_QM="meshlab_zh_CN.qm"
QTBASE_QM="qtbase_zh_CN.qm"

mkdir -p "$TARGET_TRANSLATIONS_DIR"

MESHLAB_CANDIDATES=()
QTBASE_CANDIDATES=()

add_meshlab_candidate()
{
    if [ -n "$1" ]; then
        MESHLAB_CANDIDATES+=("$1")
    fi
}

add_qtbase_candidate()
{
    if [ -n "$1" ]; then
        QTBASE_CANDIDATES+=("$1")
    fi
}

copy_to_target()
{
    local src="$1"
    local dst="$TARGET_TRANSLATIONS_DIR/$(basename "$src")"
    local src_real
    local dst_real

    src_real="$(realpath "$src")"
    dst_real="$(realpath "$dst" 2>/dev/null || echo "$dst")"

    if [ "$src_real" = "$dst_real" ]; then
        echo "$(basename "$src") already exists in $TARGET_TRANSLATIONS_DIR"
        return
    fi

    cp "$src" "$dst"
    echo "Copied $(basename "$src") to $TARGET_TRANSLATIONS_DIR"
}

first_existing_file()
{
    local file
    for file in "$@"; do
        if [ -f "$file" ]; then
            echo "$file"
            return 0
        fi
    done
    return 1
}

add_meshlab_candidate "$TARGET_TRANSLATIONS_DIR/$MESHLAB_QM"
add_meshlab_candidate "$REPO_ROOT/build-local/src/$MESHLAB_QM"
add_meshlab_candidate "$REPO_ROOT/build-local/$MESHLAB_QM"
add_meshlab_candidate "$REPO_ROOT/build-local/src/distrib/meshlab.app/Contents/Resources/translations/$MESHLAB_QM"
add_meshlab_candidate "$REPO_ROOT/build-local/src/distrib/translations/$MESHLAB_QM"

if [ -n "$SOURCE_ROOT" ]; then
    add_meshlab_candidate "$SOURCE_ROOT/$MESHLAB_QM"
    add_meshlab_candidate "$SOURCE_ROOT/translations/$MESHLAB_QM"
    add_meshlab_candidate "$SOURCE_ROOT/share/meshlab/translations/$MESHLAB_QM"
    add_meshlab_candidate "$SOURCE_ROOT/usr/share/meshlab/translations/$MESHLAB_QM"
    add_meshlab_candidate "$SOURCE_ROOT/Contents/Resources/translations/$MESHLAB_QM"
    add_meshlab_candidate "$SOURCE_ROOT/meshlab.app/Contents/Resources/translations/$MESHLAB_QM"
fi

for search_root in "$SOURCE_ROOT" "$REPO_ROOT/build-local" "$REPO_ROOT/build"; do
    if [ -n "$search_root" ] && [ -d "$search_root" ]; then
        while IFS= read -r file; do
            add_meshlab_candidate "$file"
        done < <(find "$search_root" -path "*/translations/$MESHLAB_QM" -type f 2>/dev/null | sort)
    fi
done

MESHLAB_SOURCE="$(first_existing_file "${MESHLAB_CANDIDATES[@]}")" || {
    echo "ERROR: could not find $MESHLAB_QM. Generate translations before packaging."
    exit 1
}

copy_to_target "$MESHLAB_SOURCE"

add_qtbase_candidate "$TARGET_TRANSLATIONS_DIR/$QTBASE_QM"

if [ -n "$SOURCE_ROOT" ]; then
    add_qtbase_candidate "$SOURCE_ROOT/translations/$QTBASE_QM"
    add_qtbase_candidate "$SOURCE_ROOT/share/meshlab/translations/$QTBASE_QM"
    add_qtbase_candidate "$SOURCE_ROOT/usr/share/meshlab/translations/$QTBASE_QM"
    add_qtbase_candidate "$SOURCE_ROOT/Contents/Resources/translations/$QTBASE_QM"
    add_qtbase_candidate "$SOURCE_ROOT/meshlab.app/Contents/Resources/translations/$QTBASE_QM"
fi

if [ -n "$QTDIR" ]; then
    add_qtbase_candidate "$QTDIR/translations/$QTBASE_QM"
    add_qtbase_candidate "$QTDIR/../translations/$QTBASE_QM"
fi

if [ -n "$QT_DIR" ]; then
    add_qtbase_candidate "$QT_DIR/translations/$QTBASE_QM"
    add_qtbase_candidate "$QT_DIR/../translations/$QTBASE_QM"
fi

if [ -n "$Qt5_DIR" ]; then
    add_qtbase_candidate "$Qt5_DIR/../../../translations/$QTBASE_QM"
    add_qtbase_candidate "${Qt5_DIR%/lib/cmake/Qt5}/translations/$QTBASE_QM"
fi

add_qtbase_candidate "/opt/homebrew/opt/qt@5/translations/$QTBASE_QM"
add_qtbase_candidate "/usr/local/opt/qt@5/translations/$QTBASE_QM"
add_qtbase_candidate "/usr/share/qt5/translations/$QTBASE_QM"
add_qtbase_candidate "/usr/share/qt/translations/$QTBASE_QM"

for qtbase_candidate in /c/Qt/*/*/translations/"$QTBASE_QM" C:/Qt/*/*/translations/"$QTBASE_QM"; do
    add_qtbase_candidate "$qtbase_candidate"
done

for search_root in "$QTDIR" "$QT_DIR" "${Qt5_DIR%/lib/cmake/Qt5}"; do
    if [ -n "$search_root" ] && [ -d "$search_root" ]; then
        while IFS= read -r file; do
            add_qtbase_candidate "$file"
        done < <(find "$search_root" -maxdepth 4 -path "*/translations/$QTBASE_QM" -type f 2>/dev/null | sort)
    fi
done

if QTBASE_SOURCE="$(first_existing_file "${QTBASE_CANDIDATES[@]}")"; then
    copy_to_target "$QTBASE_SOURCE"
else
    echo "WARNING: $QTBASE_QM was not found. MeshLab translations were copied, but Qt standard dialogs may remain English."
fi

echo "Translations in $TARGET_TRANSLATIONS_DIR:"
ls -la "$TARGET_TRANSLATIONS_DIR"
