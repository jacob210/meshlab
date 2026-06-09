#!/bin/bash

set -e

if [ $# -lt 1 ]; then
    echo "Usage: $0 <package-root-or-app-bundle>"
    exit 1
fi

ROOT="$1"
MESHLAB_QM="meshlab_zh_CN.qm"
QTBASE_QM="qtbase_zh_CN.qm"
TRANSLATION_DIRS=()

add_translation_dir()
{
    if [ -n "$1" ]; then
        TRANSLATION_DIRS+=("$1")
    fi
}

add_translation_dir "$ROOT"
add_translation_dir "$ROOT/Contents/Resources/translations"
add_translation_dir "$ROOT/meshlab.app/Contents/Resources/translations"
add_translation_dir "$ROOT/translations"
add_translation_dir "$ROOT/usr/share/meshlab/translations"
add_translation_dir "$ROOT/share/meshlab/translations"

FOUND_DIR=""
for dir in "${TRANSLATION_DIRS[@]}"; do
    if [ -f "$dir/$MESHLAB_QM" ]; then
        FOUND_DIR="$dir"
        break
    fi
done

if [ -z "$FOUND_DIR" ]; then
    echo "ERROR: $MESHLAB_QM was not found under $ROOT"
    echo "Checked translation directories:"
    printf '  %s\n' "${TRANSLATION_DIRS[@]}"
    exit 1
fi

echo "OK: found $FOUND_DIR/$MESHLAB_QM"

if [ -f "$FOUND_DIR/$QTBASE_QM" ]; then
    echo "OK: found $FOUND_DIR/$QTBASE_QM"
else
    echo "WARNING: $QTBASE_QM was not found under $FOUND_DIR. Qt standard dialogs may remain English."
fi

echo "Translations in $FOUND_DIR:"
ls -la "$FOUND_DIR"
