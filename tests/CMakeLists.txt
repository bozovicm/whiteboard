include(FetchContent)

FetchContent_Declare(
    Catch2
    GIT_REPOSITORY https://github.com/catchorg/Catch2.git
    GIT_TAG v3.5.2
)
FetchContent_MakeAvailable(Catch2)

add_executable(whiteboard_tests
    main.cpp
    DocumentTests.cpp
    PageTests.cpp
    OperationManagerTests.cpp
    ViewTests.cpp
    PageSceneTests.cpp
    EditToolTests.cpp
    SelectToolTests.cpp
    LineToolTests.cpp
    LineDraftTests.cpp
    LineItemTests.cpp
    test_RectangleDraft.cpp
    test_RectangleItem.cpp
    test_ImageDraft.cpp
    test_ImageItem.cpp
    test_Export.cpp
    StrokeItemTests.cpp
    PolygonItemTests.cpp
    StrokeDraftTests.cpp
    PolygonDraftTests.cpp
    CircleDraftTests.cpp
    LexerTests.cpp
    LexerInternalFunctionsTests.cpp
    ParserTests.cpp
    KalkulatorTests.cpp

)

# Enable Qt features for the test executable as well
set_target_properties(whiteboard_tests PROPERTIES
    AUTOMOC ON
    AUTOUIC ON
    AUTORCC ON
)

target_link_libraries(whiteboard_tests
    PRIVATE
        Catch2::Catch2
        whiteboard_core
        Qt${QT_VERSION_MAJOR}::Widgets
        Qt${QT_VERSION_MAJOR}::Svg
        Qt${QT_VERSION_MAJOR}::Test
)

# This helps Catch2 find the test targets
include(Catch)
catch_discover_tests(whiteboard_tests)
