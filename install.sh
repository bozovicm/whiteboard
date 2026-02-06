#!/usr/bin/env bash
set -e

PROJECT_DIR="$(cd "$(dirname "$0")" && pwd)"
BUILD_DIR="$PROJECT_DIR/build/release"

echo "project dir: $PROJECT_DIR"
echo "build dir: $BUILD_DIR"

find_qt_prefix() {
    if [[ -n "$Qt6_DIR" ]]; then
        dirname "$(dirname "$Qt6_DIR")"
        return
    fi

    if command -v qmake >/dev/null; then
        qmake -query QT_INSTALL_PREFIX
        return
    fi

    if command -v qtpaths >/dev/null; then
        qtpaths --install-prefix
        return
    fi

    return 1
}

QT_PREFIX=$(find_qt_prefix) || {
    echo "qt 6 not found. install Qt and make sure qmake/qtpaths is in PATH."
    exit 1
}

echo "using qt prefix: $QT_PREFIX"

cmake -S "$PROJECT_DIR" -B "$BUILD_DIR" \
    -DCMAKE_BUILD_TYPE=Release \
    -DCMAKE_PREFIX_PATH="$QT_PREFIX"

cmake --build "$BUILD_DIR"

OS="$(uname)"

if [[ "$OS" == "Linux" ]]; then
    DESKTOP_FILE="$HOME/.local/share/applications/whiteboard.desktop"

    mkdir -p "$(dirname "$DESKTOP_FILE")"

    cat > "$DESKTOP_FILE" <<EOF
[Desktop Entry]
Type=Application
Name=Whiteboard
Exec=$BUILD_DIR/whiteboard
Icon=$PROJECT_DIR/icon.png
Terminal=false
Categories=Utility;
EOF

    chmod +x "$DESKTOP_FILE"
    ln -sf "$DESKTOP_FILE" "$HOME/Desktop/whiteboard.desktop"

    echo "desktop shortcut created"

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