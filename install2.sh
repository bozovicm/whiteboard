#!/usr/bin/env bash
set -e

PROJECT_DIR="$(cd "$(dirname "$0")" && pwd)"
BUILD_DIR="$PROJECT_DIR/build/release"

echo "project dir: $PROJECT_DIR"
echo "build dir: $BUILD_DIR"

OS="$(uname)"

find_qt_prefix() {
    local qt_roots=(
        "$HOME/Qt"
        "/opt/Qt"
        "/usr/local/Qt"
    )

    for root in "${qt_roots[@]}"; do
        if [[ -d "$root" ]]; then
            found_dir="$(basename "$(find $root -mindepth 1 -maxdepth 1 -type d -regex '.*/6\..*\..*' | head -n1)")"
            if [[ $? -eq 0 ]]; then
                if [[ $OS == "Darwin" ]]; then
                    echo $root/$found_dir/macos/bin
                else
                    echo $root/$found_dir/gcc_64
                fi
                return 0
            fi
        fi
    done
    
    if [[ -n "$Qt6_DIR" ]]; then
        echo $(dirname "$(dirname "$Qt6_DIR")")
        return 0
    fi

    if [[ -n "$CMAKE_PREFIX_PATH" ]]; then
        echo "$CMAKE_PREFIX_PATH"
        return 0
    fi

    if command -v qmake >/dev/null; then
        echo $(qmake -query QT_INSTALL_PREFIX)
        return 0
    fi

    if command -v qtpaths >/dev/null; then
        echo $(qtpaths --install-prefix)
        return 0
    fi

    return 1
}


QT_PREFIX=$(find_qt_prefix) || {
    echo "qt 6 not found. install Qt and make sure qmake/qtpaths is in PATH."
    exit 1
}

echo "using qt prefix: $QT_PREFIX"

if [[ -d "$BUILD_DIR" ]]; then
    rm -rf "$BUILD_DIR"
fi

cmake -S "$PROJECT_DIR" -B "$BUILD_DIR" \
    -DCMAKE_PREFIX_PATH=$QT_PREFIX \
    -DQt6_DIR=$QT_PREFIX/lib/cmake/Qt6 \
    -DBUILD_TESTING=OFF \
    -DENABLE_TESTS=OFF

if [ $? -ne 0 ]; then
    echo "build configuration failed"
    rm -rf $BUILD_DIR
    exit 1
fi

cmake --build "$BUILD_DIR" --target whiteboard
if [ $? -ne 0 ]; then
    echo "build failed"
    rm -rf $BUILD_DIR
    exit 1
fi

if [[ "$OS" == "Linux" ]]; then
    DESKTOP_FILE="$HOME/.local/share/applications/whiteboard.desktop"

    mkdir -p "$(dirname "$DESKTOP_FILE")"

    cat > "$DESKTOP_FILE" <<EOF
[Desktop Entry]
Type=Application
Name=whiteboard
Exec=$BUILD_DIR/whiteboard
Icon=$PROJECT_DIR/res/whiteboard.png
Terminal=false
Categories=Utility;
EOF

    chmod +x "$DESKTOP_FILE"
    echo "shortcut added to start menu"

elif [[ "$OS" == "Darwin" ]]; then
    APP="$HOME/Applications/Whiteboard.app"

    mkdir -p "$APP/Contents/MacOS"
    mkdir -p "$APP/Contents/Resources"

    cp "$BUILD_DIR/whiteboard" "$APP/Contents/MacOS/Whiteboard"
    chmod +x "$APP/Contents/MacOS/Whiteboard"

    cat > "$APP/Contents/Info.plist" <<EOF
<?xml version="1.0" encoding="UTF-8"?>
<!DOCTYPE plist PUBLIC "-//Apple//DTD PLIST 1.0//EN"
 "http://www.apple.com/DTDs/PropertyList-1.0.dtd">
<plist version="1.0">
<dict>
    <key>CFBundleExecutable</key>
    <string>Whiteboard</string>
    <key>CFBundleIdentifier</key>
    <string>com.yourname.whiteboard</string>
    <key>CFBundleName</key>
    <string>Whiteboard</string>
</dict>
</plist>
EOF

    ln -sf "$APP" "$HOME/Desktop/Whiteboard.app"
    echo "desktop shortcut created"

else
    echo "Unsupported OS: $OS"
fi

echo "installation finished"