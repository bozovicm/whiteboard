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

printf "%s\n" "original executable location: $BUILD_DIR/whiteboard"
printf "%s\n" "shortcut location: $EXEC_FULL_PATH/whiteboard"

printf "%s" "good to go? [y/n] - "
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
    DESKTOP_FILE=$EXEC_FULL_PATH/whiteboard.desktop
    touch $DESKTOP_FILE
    echo "[Desktop Entry]" >> $DESKTOP_FILE
    echo "Name=whiteboard" >> $DESKTOP_FILE
    echo "Comment=Run the whiteboard app" >> $DESKTOP_FILE
    echo "Exec=$BUILD_DIR/whiteboard" >> $DESKTOP_FILE
    echo "Icon=$PROJECT_DIR/res/whiteboard.png" >> $DESKTOP_FILE
    echo "Terminal=false" >> $DESKTOP_FILE
    echo "Type=Application" >> $DESKTOP_FILE
    echo "Categories=Utility;" >> $DESKTOP_FILE
    
    printf "%s\n" "you might need to enter a password to grant execute permissions to the .desktop file"
    sudo chmod +x $DESKTOP_FILE

    # printf "%s\n" "creating a shortcut at $EXEC_FULL_PATH..."
    # ln -sf $BUILD_DIR/whiteboard $EXEC_FULL_PATH/whiteboard
    printf "%s\n" "installation finished."

else
    printf "%s\n" "the directory $EXEC_FULL_PATH doesn't exist. reverting changes and exiting..."
    rm -rf $BUILD_DIR

fi
