#!/bin/bash

PROJECT_DIR=$(pwd)
BUILD_DIR=$PROJECT_DIR/build/testing

cd $HOME

if [ ! -d $BUILD_DIR ]; then
    mkdir -p $BUILD_DIR
fi

echo $PROJECT_DIR
echo $BUILD_DIR

printf "%s" "enter the executable's location relative to home directory: "
read FILE_DIR
printf "\n"
EXEC_FULL_PATH=$HOME/$FILE_DIR

printf "%s\n" "this will be the location of the file: $EXEC_FULL_PATH/whiteboard.desktop"
printf "%s" "is this okay? [y/n] - "
read ans
printf "\n"
if [[ $ans != "y" ]]; then
    exit 1
fi

if [ -d $EXEC_FULL_PATH ]; then
    printf "%s\n" "configuring the build..."
    export CMAKE_PREFIX_PATH=/home/ficko/Qt/6.6.3/gcc_64/lib/cmake
    cmake -S "$PROJECT_DIR" -B "$BUILD_DIR" 
    if [[ $? -ne 0 ]]; then
        printf "%s\n" "configuration failed. reverting changes and exiting..."
        rm -rf "$BUILD_DIR"
        exit 1
    fi

    printf "%s\n" "starting build..."
    cmake --build $BUILD_DIR --target all

    if [ $? -ne 0 ]; then
        printf "%s\n" "there was an error while building. reverting changes and exiting..."
        rm -rf $BUILD_DIR
        exit 1
    fi

    printf "%s\n" "creating the whiteboard.desktop file..."
    REGISTRY_FILE=$HOME/.local/share/applications/whiteboard.desktop
    SHORTCUT_FILE=$EXEC_FULL_PATH/whiteboard.desktop
    touch $REGISTRY_FILE

    echo "[Desktop Entry]" >> $REGISTRY_FILE
    echo "Name=whiteboard" >> $REGISTRY_FILE
    echo "Comment=Run the whiteboard app" >> $REGISTRY_FILE
    echo "Exec=$BUILD_DIR/whiteboard" >> $REGISTRY_FILE
    echo "Icon=$PROJECT_DIR/res/whiteboard.png" >> $REGISTRY_FILE
    echo "Terminal=false" >> $REGISTRY_FILE
    echo "Type=Application" >> $REGISTRY_FILE
    echo "Categories=Utility;" >> $REGISTRY_FILE

    printf "%s\n" "you might need to enter a password to grant execute permissions to the .desktop file"
    sudo chmod +x $REGISTRY_FILE
    cp $REGISTRY_FILE $SHORTCUT_FILE
    printf "%s\n\n" "installation finished."
    printf "%s\n" "you might need to right click the file > Allow launching if it doesn't work."

else
    printf "%s\n" "the directory $EXEC_FULL_PATH doesn't exist. reverting changes and exiting..."
    rm -rf $BUILD_DIR
fi
