cmake_minimum_required(VERSION 3.16)

project(whiteboard VERSION 0.1 LANGUAGES CXX)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets)
# find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets)
find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets Svg)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets Svg)

set(DATA_SOURCES
    # models
    src/data/model/Document.hpp        src/data/model/Document.cpp
    src/data/model/Page.hpp            src/data/model/Page.cpp
    src/data/model/DrawableFactory.hpp
    src/data/model/PageSize.hpp
    src/data/model/PageTheme.hpp

    # drawables
    ## elements
    src/data/model/drawables/DrawableData.hpp
    src/data/model/drawables/DrawableElement.hpp

    ## drafts
    src/data/model/drawables/drafts/DrawableDraft.hpp
    src/data/model/drawables/drafts/StrokeDraft.hpp    src/data/model/drawables/drafts/StrokeDraft.cpp
    src/data/model/drawables/drafts/MarkerDraft.hpp    src/data/model/drawables/drafts/MarkerDraft.cpp
    src/data/model/drawables/drafts/RectangleDraft.hpp src/data/model/drawables/drafts/RectangleDraft.cpp
    src/data/model/drawables/drafts/LineDraft.hpp      src/data/model/drawables/drafts/LineDraft.cpp
    src/data/model/drawables/drafts/ImageDraft.hpp     src/data/model/drawables/drafts/ImageDraft.cpp
    src/data/model/drawables/drafts/CircleDraft.hpp     src/data/model/drawables/drafts/CircleDraft.cpp
    src/data/model/drawables/drafts/PolygonDraft.hpp     src/data/model/drawables/drafts/PolygonDraft.cpp

    #src/data/model/drawables/drafts/TextDraft.hpp      src/data/model/drawables/drafts/TextDraft.cpp


    ## items
    src/data/model/drawables/items/DrawableItem.hpp
    src/data/model/drawables/items/StrokeItem.hpp    src/data/model/drawables/items/StrokeItem.cpp
    src/data/model/drawables/items/MarkerItem.hpp    src/data/model/drawables/items/MarkerItem.cpp
    src/data/model/drawables/items/RectangleItem.hpp src/data/model/drawables/items/RectangleItem.cpp
    src/data/model/drawables/items/LineItem.hpp      src/data/model/drawables/items/LineItem.cpp
    src/data/model/drawables/items/ImageItem.hpp     src/data/model/drawables/items/ImageItem.cpp
    src/data/model/drawables/items/CircleItem.hpp     src/data/model/drawables/items/CircleItem.cpp
    #src/data/model/drawables/items/TextItem.hpp      src/data/model/drawables/items/TextItem.cpp
    src/data/model/drawables/items/PolygonItem.hpp     src/data/model/drawables/items/PolygonItem.cpp

    # backend
    src/data/backend/Backend.hpp
    src/data/backend/LocalBackend.hpp   src/data/backend/LocalBackend.cpp
    src/data/backend/BackendManager.hpp src/data/backend/BackendManager.cpp

    # commands
    src/data/model/commands/AddElementCmd.hpp
    src/data/model/commands/RemoveElementCmd.hpp
    src/data/model/commands/AddPageCmd.hpp
    src/data/model/commands/RemovePageCmd.hpp
    src/data/model/commands/EditElementCmd.hpp
    src/data/model/commands/EditPageCmd.hpp
)

set(VIEW_SOURCES
    src/view/View.hpp      src/view/View.cpp
    src/view/PageScene.hpp src/view/PageScene.cpp

    # operations
    src/view/operations/OperationManager.hpp
    src/view/operations/Operation.hpp
    src/view/operations/AddItemOperation.hpp
    src/view/operations/EditItemOperation.hpp
    src/view/operations/RemoveItemOperation.hpp
    src/view/operations/AddPageOperation.hpp
    src/view/operations/EditPageOperation.hpp
    src/view/operations/RemovePageOperation.hpp

    # ui
    src/view/ui/UiManager.hpp        src/view/ui/UiManager.cpp
    src/view/ui/CursorManager.hpp    src/view/ui/CursorManager.cpp
    src/view/toolbar/ToolBarView.hpp src/view/toolbar/ToolBarView.cpp
)

set(CONTROLLER_SOURCES
    src/controller/Controller.hpp  src/controller/Controller.cpp
    src/controller/ToolManager.hpp src/controller/ToolManager.cpp
    src/controller/Logger.hpp      src/controller/Logger.cpp

    # tools
    src/controller/tools/Tool.hpp
    src/controller/tools/StrokeTool.hpp    src/controller/tools/StrokeTool.cpp
    src/controller/tools/MarkerTool.hpp    src/controller/tools/MarkerTool.cpp
    src/controller/tools/RectangleTool.hpp src/controller/tools/RectangleTool.cpp
    src/controller/tools/LineTool.hpp      src/controller/tools/LineTool.cpp
    src/controller/tools/ImageTool.hpp     src/controller/tools/ImageTool.cpp
    src/controller/tools/EditTool.hpp      src/controller/tools/EditTool.cpp
    src/controller/tools/MoveTool.hpp      src/controller/tools/MoveTool.cpp
    src/controller/tools/SelectTool.hpp    src/controller/tools/SelectTool.cpp
    src/controller/tools/EraserTool.hpp    src/controller/tools/EraserTool.cpp
    src/controller/tools/Export.hpp        src/controller/tools/Export.cpp
    src/controller/tools/CircleTool.hpp    src/controller/tools/CircleTool.cpp
    src/controller/tools/PolygonTool.hpp    src/controller/tools/PolygonTool.cpp
    #src/controller/tools/TextTool.hpp      src/controller/tools/TextTool.cpp

    # requests
    src/controller/communication/Request.hpp
    src/controller/communication/AddItemRequestModel.hpp
    src/controller/communication/AddPageRequestModel.hpp
    src/controller/communication/RemoveItemRequestModel.hpp
    src/controller/communication/RemovePageRequestModel.hpp
    src/controller/communication/EditPageRequestModel.hpp
    src/controller/communication/EditItemRequestModel.hpp

    # responses
    src/controller/communication/Response.hpp
    src/controller/communication/AddItemResponse.hpp
    src/controller/communication/RemoveItemResponse.hpp
    src/controller/communication/AddPageResponse.hpp
    src/controller/communication/RemovePageResponse.hpp
    src/controller/communication/EditPageResponse.hpp
    src/controller/communication/EditItemResponse.hpp
    src/controller/communication/ErrorResponse.hpp
)

set(PROJECT_SOURCES
        src/main.cpp
        src/mainwindow.cpp
        src/mainwindow.h
        src/mainwindow.ui
        ${DATA_SOURCES}
        ${VIEW_SOURCES}
        ${CONTROLLER_SOURCES}
       # ${COMMANDS_SOURCES}
)

if(${QT_VERSION_MAJOR} GREATER_EQUAL 6)
    qt_add_executable(whiteboard
        MANUAL_FINALIZATION
        ${PROJECT_SOURCES}
        res/resources.qrc
    )
# Define target properties for Android with Qt 6 as:
#    set_property(TARGET whiteboard APPEND PROPERTY QT_ANDROID_PACKAGE_SOURCE_DIR
#                 ${CMAKE_CURRENT_SOURCE_DIR}/android)
# For more information, see https://doc.qt.io/qt-6/qt-add-executable.html#target-creation
else()
    if(ANDROID)
        add_library(whiteboard SHARED
            ${PROJECT_SOURCES}
        )
# Define properties for Android with Qt 5 after find_package() calls as:
#    set(ANDROID_PACKAGE_SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/android")
    else()
        add_executable(whiteboard
            ${PROJECT_SOURCES}
        )
    endif()
endif()

target_include_directories(whiteboard
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}
        ${CMAKE_CURRENT_SOURCE_DIR}/src/data
        ${CMAKE_CURRENT_SOURCE_DIR}/src/data/model
        ${CMAKE_CURRENT_SOURCE_DIR}/src/data/model/commands
        ${CMAKE_CURRENT_SOURCE_DIR}/src/data/model/drawables
        ${CMAKE_CURRENT_SOURCE_DIR}/src/data/model/drawables/items
        ${CMAKE_CURRENT_SOURCE_DIR}/src/data/model/drawables/drafts
        ${CMAKE_CURRENT_SOURCE_DIR}/src/view/operations
        ${CMAKE_CURRENT_SOURCE_DIR}/src/data/backend
        ${CMAKE_CURRENT_SOURCE_DIR}/src/controller/communication
        ${CMAKE_CURRENT_SOURCE_DIR}/src/view
        ${CMAKE_CURRENT_SOURCE_DIR}/src/view/ui
        ${CMAKE_CURRENT_SOURCE_DIR}/src/controller
        ${CMAKE_CURRENT_SOURCE_DIR}/src/controller/tools
        ${CMAKE_CURRENT_SOURCE_DIR}/src/commands
        ${CMAKE_CURRENT_SOURCE_DIR}/src/view/toolbar
)
target_link_libraries(whiteboard PRIVATE Qt${QT_VERSION_MAJOR}::Widgets Qt${QT_VERSION_MAJOR}::Svg)

# Qt for iOS sets MACOSX_BUNDLE_GUI_IDENTIFIER automatically since Qt 6.1.
# If you are developing for iOS or macOS you should consider setting an
# explicit, fixed bundle identifier manually though.
if(${QT_VERSION} VERSION_LESS 6.1.0)
  set(BUNDLE_ID_OPTION MACOSX_BUNDLE_GUI_IDENTIFIER com.example.whiteboard)
endif()
set_target_properties(whiteboard PROPERTIES
    ${BUNDLE_ID_OPTION}
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

include(GNUInstallDirs)
install(TARGETS whiteboard
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

if(QT_VERSION_MAJOR EQUAL 6)
    qt_finalize_executable(whiteboard)
endif()




# TESTOVI
add_executable(tests
    src/data/model/drawables/drafts/test_RectangleDraft.cpp
    src/data/model/drawables/drafts/RectangleDraft.cpp  # implementacija koja ti treba

    src/data/model/drawables/drafts/catch.hpp

    src/data/model/drawables/items/test_RectangleItem.cpp
    src/data/model/drawables/items/RectangleItem.cpp

    src/data/model/drawables/drafts/test_ImageDraft.cpp
    src/data/model/drawables/drafts/ImageDraft.cpp

    src/data/model/drawables/items/test_ImageItem.cpp
        src/data/model/drawables/items/ImageItem.cpp

)

target_include_directories(tests PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}                       # root
    ${CMAKE_CURRENT_SOURCE_DIR}/src/data             # data
    ${CMAKE_CURRENT_SOURCE_DIR}/src/data/model       # model
    ${CMAKE_CURRENT_SOURCE_DIR}/src/data/model/drawables
    ${CMAKE_CURRENT_SOURCE_DIR}/src/data/model/drawables/drafts
    ${CMAKE_CURRENT_SOURCE_DIR}/src/data/model/drawables/items
    ${CMAKE_CURRENT_SOURCE_DIR}/src/view/operations
    ${CMAKE_CURRENT_SOURCE_DIR}/src/controller
    ${CMAKE_CURRENT_SOURCE_DIR}/src/controller/tools
)


target_link_libraries(tests PRIVATE Qt${QT_VERSION_MAJOR}::Widgets)
