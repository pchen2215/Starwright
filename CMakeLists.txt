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
# Add SFML
FetchContent_Declare(SFML GIT_REPOSITORY https://github.com/SFML/SFML.git
                          GIT_TAG 3.0.1
						  GIT_SHALLOW ON
						  EXCLUDE_FROM_ALL)
FetchContent_MakeAvailable(SFML)

# Add TGUI
set(TGUI_BACKEND SFML_GRAPHICS)
FetchContent_Declare(TGUI GIT_REPOSITORY https://github.com/texus/TGUI
                          GIT_TAG v1.9.0
						  GIT_SHALLOW ON
						  EXCLUDE_FROM_ALL)
FetchContent_MakeAvailable(TGUI)

# =============================================================================
set(LIBRARIES SFML::Graphics
              TGUI::TGUI)

# =============================================================================
add_executable(${PROJECT_NAME} ${SOURCE_FILES})
target_include_directories(${PROJECT_NAME} PRIVATE ${SOURCE_DIR})
target_link_libraries(${PROJECT_NAME} PRIVATE ${LIBRARIES})
target_precompile_headers(${PROJECT_NAME} PRIVATE ${SOURCE_DIR}/pch.h)

# Copy resources to executable directory
file(COPY resources DESTINATION ${CMAKE_CURRENT_BINARY_DIR})
