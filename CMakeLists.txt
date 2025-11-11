cmake_minimum_required(VERSION 3.16)

project(bookshelfplus VERSION 0.1 LANGUAGES CXX)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOUIC_SEARCH_PATHS "${CMAKE_SOURCE_DIR}/ui")
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets)

set(PROJECT_SOURCES
        core/main.cpp
        core/windows/mainwindow.cpp
        core/windows/bookwindow.cpp
        core/windows/readerwindow.cpp
        core/windows/issuewindow.cpp
        core/windows/mainwindow.h
        core/windows/bookwindow.h
        core/windows/readerwindow.h
        core/windows/issuewindow.h
        ui/mainwindow.ui
        ui/bookwindow.ui
        ui/readerwindow.ui
        ui/issuewindow.ui
)

if(${QT_VERSION_MAJOR} GREATER_EQUAL 6)
    qt_add_executable(bookshelfplus
        MANUAL_FINALIZATION
        ${PROJECT_SOURCES}
        core/lists/booklist.h core/lists/booklist.cpp
        core/lists/readerlist.h core/lists/readerlist.cpp
        core/lists/issuelist.h core/lists/issuelist.cpp
        data/bookData.csv
        data/readerData.csv
        data/issueData.csv
        core/lists/readerhashtable.h core/lists/readerhashtable.cpp
        core/lists/bookavltree.h core/lists/bookavltree.cpp
    )
# Define target properties for Android with Qt 6 as:
#    set_property(TARGET bookshelfplus APPEND PROPERTY QT_ANDROID_PACKAGE_SOURCE_DIR
#                 ${CMAKE_CURRENT_SOURCE_DIR}/android)
# For more information, see https://doc.qt.io/qt-6/qt-add-executable.html#target-creation
else()
    if(ANDROID)
        add_library(bookshelfplus SHARED
            ${PROJECT_SOURCES}
        )
# Define properties for Android with Qt 5 after find_package() calls as:
#    set(ANDROID_PACKAGE_SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/android")
    else()
        add_executable(bookshelfplus
            ${PROJECT_SOURCES}
        )
    endif()
endif()

target_link_libraries(bookshelfplus PRIVATE Qt${QT_VERSION_MAJOR}::Widgets)

# Qt for iOS sets MACOSX_BUNDLE_GUI_IDENTIFIER automatically since Qt 6.1.
# If you are developing for iOS or macOS you should consider setting an
# explicit, fixed bundle identifier manually though.
if(${QT_VERSION} VERSION_LESS 6.1.0)
  set(BUNDLE_ID_OPTION MACOSX_BUNDLE_GUI_IDENTIFIER com.example.bookshelfplus)
endif()
set_target_properties(bookshelfplus PROPERTIES
    ${BUNDLE_ID_OPTION}
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

include(GNUInstallDirs)
install(TARGETS bookshelfplus
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

if(QT_VERSION_MAJOR EQUAL 6)
    qt_finalize_executable(bookshelfplus)
endif()
