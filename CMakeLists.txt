cmake_minimum_required(VERSION 3.16)

project(whiteboard VERSION 0.1 LANGUAGES CXX)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets Svg Test)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets Svg Test)

enable_testing()

set(DATA_SOURCES
    # models
    src/data/model/Document.hpp        src/data/model/Document.cpp
    src/data/model/Page.hpp            src/data/model/Page.cpp
    src/data/model/DrawableFactory.hpp
    src/data/model/PageSize.hpp
    src/data/model/PageTheme.hpp
    src/data/model/drawables/DrawableData.hpp
    src/data/model/drawables/DrawableElement.hpp
    src/data/model/drawables/drafts/DrawableDraft.hpp
    src/data/model/drawables/drafts/StrokeDraft.hpp    src/data/model/drawables/drafts/StrokeDraft.cpp
    src/data/model/drawables/drafts/MarkerDraft.hpp    src/data/model/drawables/drafts/MarkerDraft.cpp
    src/data/model/drawables/drafts/RectangleDraft.hpp src/data/model/drawables/drafts/RectangleDraft.cpp
    src/data/model/drawables/drafts/LineDraft.hpp      src/data/model/drawables/drafts/LineDraft.cpp
    src/data/model/drawables/drafts/ImageDraft.hpp     src/data/model/drawables/drafts/ImageDraft.cpp
    src/data/model/drawables/drafts/CircleDraft.hpp    src/data/model/drawables/drafts/CircleDraft.cpp
    src/data/model/drawables/drafts/PolygonDraft.hpp   src/data/model/drawables/drafts/PolygonDraft.cpp
    src/data/model/drawables/items/DrawableItem.hpp
    src/data/model/drawables/items/StrokeItem.hpp      src/data/model/drawables/items/StrokeItem.cpp
    src/data/model/drawables/items/MarkerItem.hpp      src/data/model/drawables/items/MarkerItem.cpp
    src/data/model/drawables/items/RectangleItem.hpp   src/data/model/drawables/items/RectangleItem.cpp
    src/data/model/drawables/items/LineItem.hpp       src/data/model/drawables/items/LineItem.cpp
    src/data/model/drawables/items/ImageItem.hpp      src/data/model/drawables/items/ImageItem.cpp
    src/data/model/drawables/items/CircleItem.hpp     src/data/model/drawables/items/CircleItem.cpp
    src/data/model/drawables/items/PolygonItem.hpp    src/data/model/drawables/items/PolygonItem.cpp
    src/data/backend/Backend.hpp
    src/data/backend/LocalBackend.hpp   src/data/backend/LocalBackend.cpp
    src/data/backend/BackendManager.hpp src/data/backend/BackendManager.cpp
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
    src/view/operations/OperationManager.hpp
    src/view/operations/Operation.hpp
    src/view/operations/AddItemOperation.hpp
    src/view/operations/EditItemOperation.hpp
    src/view/operations/RemoveItemOperation.hpp
    src/view/operations/AddPageOperation.hpp
    src/view/operations/EditPageOperation.hpp
    src/view/operations/RemovePageOperation.hpp
    src/view/ui/UiManager.hpp        src/view/ui/UiManager.cpp
    src/view/ui/CursorManager.hpp    src/view/ui/CursorManager.cpp
    src/view/toolbar/ToolBarView.hpp src/view/toolbar/ToolBarView.cpp
)

set(CONTROLLER_SOURCES
    src/controller/Controller.hpp  src/controller/Controller.cpp
    src/controller/ToolManager.hpp src/controller/ToolManager.cpp
    src/controller/Logger.hpp      src/controller/Logger.cpp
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
    src/controller/tools/PolygonTool.hpp   src/controller/tools/PolygonTool.cpp
    src/controller/communication/Request.hpp
    src/controller/communication/AddItemRequestModel.hpp
    src/controller/communication/AddPageRequestModel.hpp
    src/controller/communication/RemoveItemRequestModel.hpp
    src/controller/communication/RemovePageRequestModel.hpp
    src/controller/communication/EditPageRequestModel.hpp
    src/controller/communication/EditItemRequestModel.hpp
    src/controller/communication/Response.hpp
    src/controller/communication/AddItemResponse.hpp
    src/controller/communication/RemoveItemResponse.hpp
    src/controller/communication/AddPageResponse.hpp
    src/controller/communication/RemovePageResponse.hpp
    src/controller/communication/EditPageResponse.hpp
    src/controller/communication/EditItemResponse.hpp
    src/controller/communication/ErrorResponse.hpp
)

set(DESMOS_SOURCES
    src/controller/tools/Desmos/cvor.cpp
    src/controller/tools/Desmos/cvor.h
    src/controller/tools/Desmos/lexer.cpp
    src/controller/tools/Desmos/lexer.h
    src/controller/tools/Desmos/parser.cpp
    src/controller/tools/Desmos/parser.h
    src/controller/tools/Desmos/token.cpp
    src/controller/tools/Desmos/token.h

    src/controller/tools/Desmos/desmos_qgraphics_view.cpp
    src/controller/tools/Desmos/desmos_qgraphics_view.h
    src/controller/tools/Desmos/desmos_function_box.cpp
    src/controller/tools/Desmos/desmos_function_box.h

    src/controller/tools/Desmos/mini_window.cpp
    src/controller/tools/Desmos/mini_window.h
    src/controller/tools/Desmos/mini_window_desmos.cpp
    src/controller/tools/Desmos/mini_window_desmos.h
    src/controller/tools/Desmos/mini_window_kalkulator.cpp
    src/controller/tools/Desmos/mini_window_kalkulator.h
)

set(CORE_SOURCES
    src/mainwindow.cpp
    src/mainwindow.h
    src/mainwindow.ui
    ${DATA_SOURCES}
    ${VIEW_SOURCES}
    ${CONTROLLER_SOURCES}
    ${DESMOS_SOURCES}
)

# 1. Create the library
add_library(whiteboard_core STATIC
    ${CORE_SOURCES}
)

# 2. PUBLIC includes and links so tests inherit them
target_include_directories(whiteboard_core
    PUBLIC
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

target_link_libraries(whiteboard_core PUBLIC
    Qt${QT_VERSION_MAJOR}::Widgets
    Qt${QT_VERSION_MAJOR}::Svg
)

# 3. Executable setup
if(${QT_VERSION_MAJOR} GREATER_EQUAL 6)
    qt_add_executable(whiteboard MANUAL_FINALIZATION src/main.cpp res/resources.qrc)
else()
    if(ANDROID)
        add_library(whiteboard SHARED src/main.cpp res/resources.qrc)
    else()
        add_executable(whiteboard src/main.cpp res/resources.qrc)
    endif()
endif()

target_link_libraries(whiteboard PRIVATE whiteboard_core)

# 4. Add tests
add_subdirectory(tests)

# Properties and install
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
