cmake_minimum_required(VERSION 3.16)

project(ressources_alloc VERSION 0.1 LANGUAGES CXX)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets)

set(PROJECT_SOURCES
        src/main.cpp
        src/mainwindow.cpp
        include/mainwindow.h
        forms/mainwindow.ui
        include/StaticAllocation.h
        include/DynamicAllocation.h
        include/MaxMinAllocation.h
        include/PriorityAllocation.h
        include/WeightedFairAllocation.h
        include/DRFAllocation.h
        src/StaticAllocation.cpp
        src/DynamicAllocation.cpp
        src/MaxMinAllocation.cpp
        src/PriorityAllocation.cpp
        src/WeightedFairAllocation.cpp
        src/DRFAllocation.cpp
        include/IAllocationStrategy.h
        include/ResourceModel.h
        include/MetricsCalculator.h
        src/MetricsCalculator.cpp
)

# Include the header directory
include_directories(include)

if(${QT_VERSION_MAJOR} GREATER_EQUAL 6)
    qt_add_executable(ressources_alloc
        MANUAL_FINALIZATION
        ${PROJECT_SOURCES}
    )
# Define target properties for Android with Qt 6 as:
#    set_property(TARGET ressources_alloc APPEND PROPERTY QT_ANDROID_PACKAGE_SOURCE_DIR
#                 ${CMAKE_CURRENT_SOURCE_DIR}/android)
# For more information, see https://doc.qt.io/qt-6/qt-add-executable.html#target-creation
else()
    if(ANDROID)
        add_library(ressources_alloc SHARED
            ${PROJECT_SOURCES}
        )
# Define properties for Android with Qt 5 after find_package() calls as:
#    set(ANDROID_PACKAGE_SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/android")
    else()
        add_executable(ressources_alloc
            ${PROJECT_SOURCES}
        )
    endif()
endif()

target_link_libraries(ressources_alloc PRIVATE Qt${QT_VERSION_MAJOR}::Widgets)

# Qt for iOS sets MACOSX_BUNDLE_GUI_IDENTIFIER automatically since Qt 6.1.
# If you are developing for iOS or macOS you should consider setting an
# explicit, fixed bundle identifier manually though.
if(${QT_VERSION} VERSION_LESS 6.1.0)
  set(BUNDLE_ID_OPTION MACOSX_BUNDLE_GUI_IDENTIFIER com.example.ressources_alloc)
endif()
set_target_properties(ressources_alloc PROPERTIES
    ${BUNDLE_ID_OPTION}
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

# Tell AUTOUIC to look in the forms directory
set_property(TARGET ressources_alloc APPEND PROPERTY AUTOUIC_SEARCH_PATHS forms)

include(GNUInstallDirs)
install(TARGETS ressources_alloc
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

if(QT_VERSION_MAJOR EQUAL 6)
    qt_finalize_executable(ressources_alloc)
endif()
