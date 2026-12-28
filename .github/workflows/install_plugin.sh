#!/bin/sh
set -eu

BUILD_DIR="${1:-build}"
MODE="${2:-system}"
UNINSTALL="${3:-install}"

find_bundle() {
    find "$BUILD_DIR" -type d -name "PAMA VOX.$1" -print 2>/dev/null | sort | tail -n 1
}

install_bundle() {
    format="$1"
    source_path="$2"
    if [ "$MODE" = "user" ]; then
        case "$format" in
            vst3) destination="$HOME/Library/Audio/Plug-Ins/VST3" ;;
            component) destination="$HOME/Library/Audio/Plug-Ins/Components" ;;
        esac
    else
        case "$format" in
            vst3) destination="/Library/Audio/Plug-Ins/VST3" ;;
            component) destination="/Library/Audio/Plug-Ins/Components" ;;
        esac
    fi

    target="$destination/$(basename "$source_path")"
    if [ "$UNINSTALL" = "uninstall" ]; then
        if [ -e "$target" ]; then
            if [ "$MODE" = "system" ]; then
                sudo rm -rf "$target"
            else
                rm -rf "$target"
            fi
            echo "Removed $target"
        else
            echo "PAMA VOX is not installed at $target"
        fi
        return
    fi

    if [ "$MODE" = "system" ]; then
        sudo mkdir -p "$destination"
        sudo rm -rf "$target"
        sudo cp -R "$source_path" "$target"
    else
        mkdir -p "$destination"
        rm -rf "$target"
        cp -R "$source_path" "$target"
    fi
    echo "Installed $(basename "$source_path") to $target"
}

if [ ! -d "$BUILD_DIR" ]; then
    echo "Build directory '$BUILD_DIR' was not found." >&2
    echo "Run CMake and compile PAMAVOX_VST3/PAMAVOX_AU first." >&2
    exit 1
fi

found=0
vst3="$(find_bundle vst3)"
if [ -n "$vst3" ]; then
    found=1
    install_bundle vst3 "$vst3"
fi

au="$(find_bundle component)"
if [ -n "$au" ]; then
    found=1
    install_bundle component "$au"
fi

if [ "$found" -eq 0 ]; then
    echo "No PAMA VOX VST3 or AU bundle was found below '$BUILD_DIR'." >&2
    echo "Compile PAMAVOX_VST3 and/or PAMAVOX_AU first." >&2
    exit 1
fi

echo "Rescan plugins in your DAW."
