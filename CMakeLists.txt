# =============================================================================
cmake_minimum_required(VERSION 3.16)
project(ProjectGuidestar)
include(FetchContent)

# Build Config
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED True)
set(BUILD_SHARED_LIBS OFF)

if (MSVC)
    set(CMAKE_CXX_FLAGS_DEBUG "${CMAKE_CXX_FLAGS_DEBUG} /DDEBUG")
    set(CMAKE_CXX_FLAGS_RELEASE "/O2")
else()
    set(CMAKE_CXX_FLAGS_DEBUG "${CMAKE_CXX_FLAGS_DEBUG} -DDEBUG")
    set(CMAKE_CXX_FLAGS_RELEASE "-O3")
endif()

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR})
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR})

# =============================================================================
set(EXTERNAL_DIR external)

set(SOURCE_DIR source)
file(GLOB_RECURSE SOURCE_FILES ${SOURCE_DIR}/*.cpp)

# =============================================================================
add_subdirectory(${EXTERNAL_DIR}/SDL)
add_subdirectory(${EXTERNAL_DIR}/SDL_ttf)

# Add TGUI
set(TGUI_BACKEND SDL_RENDERER)
FetchContent_Declare(TGUI GIT_REPOSITORY https://github.com/texus/TGUI
                          GIT_TAG v1.9.0)
FetchContent_MakeAvailable(TGUI)

# =============================================================================
set(LIBRARIES SDL3::SDL3
              SDL3_ttf::SDL3_ttf
              TGUI::TGUI)

# =============================================================================
add_executable(${PROJECT_NAME} ${SOURCE_FILES})
target_include_directories(${PROJECT_NAME} PRIVATE ${SOURCE_DIR})
target_link_libraries(${PROJECT_NAME} PRIVATE ${LIBRARIES})
target_precompile_headers(${PROJECT_NAME} PRIVATE ${SOURCE_DIR}/pch.h)

# Copy resources to executable directory
file(COPY resources DESTINATION ${CMAKE_CURRENT_BINARY_DIR})
