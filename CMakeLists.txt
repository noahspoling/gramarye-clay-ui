cmake_minimum_required(VERSION 3.27)
project(gramarye-clay-ui C)
set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)

# WebAssembly toggle
option(BUILD_WEB "Build with Emscripten (WebAssembly)" OFF)

if(EMSCRIPTEN OR BUILD_WEB)
    set(PLATFORM Web CACHE STRING "" FORCE)
    set(CMAKE_EXECUTABLE_SUFFIX ".html")
endif()

# Option to build as shared or static (default static)
option(BUILD_SHARED_LIBS "Build shared library" OFF)

# Fetch gramarye-libcore
include(FetchContent)
FetchContent_Declare(
    gramarye_libcore
    GIT_REPOSITORY "https://github.com/noahspoling/gramarye-libcore.git"
    GIT_TAG "main"
    GIT_PROGRESS TRUE
    GIT_SHALLOW TRUE
)

# Check if target already exists (from parent using local modules)
if(NOT TARGET gramarye-libcore)
    if(USE_LOCAL_MODULES AND EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/../gramarye-libcore/CMakeLists.txt")
        message(STATUS "gramarye-clay-ui: Using local gramarye-libcore")
        add_subdirectory(${CMAKE_CURRENT_SOURCE_DIR}/../gramarye-libcore gramarye-libcore)
    else()
        FetchContent_MakeAvailable(gramarye_libcore)
    endif()
endif()

# Collect source files
file(GLOB SRC_FILES "src/*.c")

# Create library
add_library(gramarye-clay-ui 
    ${SRC_FILES}
)

# Add include directories
target_include_directories(gramarye-clay-ui PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)

# Link against dependencies
target_link_libraries(gramarye-clay-ui PUBLIC 
    gramarye-libcore
)

# Note: clay.h is expected to be provided by the parent project
# The parent project should include clay.h before including gramarye_clay_ui/ui_components.h

# Export for CMake
option(GRAMARYE_CLAY_UI_INSTALL "Install gramarye-clay-ui" OFF)

if(GRAMARYE_CLAY_UI_INSTALL)
    include(GNUInstallDirs)
    install(TARGETS gramarye-clay-ui
        EXPORT clayUiTargets
        ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
        LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
        RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    )

    install(EXPORT clayUiTargets
        FILE clayUiTargets.cmake
        NAMESPACE gramarye-clay-ui::
        DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/clay-ui
    )
endif()

# For FetchContent compatibility
if(NOT TARGET gramarye-clay-ui::gramarye-clay-ui)
    add_library(gramarye-clay-ui::gramarye-clay-ui ALIAS gramarye-clay-ui)
endif()

