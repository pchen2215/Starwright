# =================================================================================================

cmake_minimum_required(VERSION 3.30)
project(Starwright)
include(FetchContent)

# Build Config
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(BUILD_SHARED_LIBS OFF)

set(CMAKE_INTERPROCEDURAL_OPTIMIZATION_RELEASE TRUE)

if (MSVC)
    set(CMAKE_CXX_FLAGS_DEBUG "${CMAKE_CXX_FLAGS_DEBUG} /DDEBUG")
    set(CMAKE_CXX_FLAGS_RELEASE "/O2")
else()
    set(CMAKE_CXX_FLAGS_DEBUG "${CMAKE_CXX_FLAGS_DEBUG} -DDEBUG")
    set(CMAKE_CXX_FLAGS_RELEASE "-O3")
endif()

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR})

# =================================================================================================

set(SOURCE_DIR source)
file(GLOB_RECURSE SOURCE_FILES ${SOURCE_DIR}/*.cpp)

# =================================================================================================

# Add SDL
FetchContent_Declare(SDL3 GIT_REPOSITORY https://github.com/libsdl-org/SDL
                          GIT_TAG release-3.4.14
                          GIT_SHALLOW ON
                          EXCLUDE_FROM_ALL)
FetchContent_MakeAvailable(SDL3)

# Add SDL_ttf
FetchContent_Declare(SDL_ttf GIT_REPOSITORY https://github.com/libsdl-org/SDL_ttf
                             GIT_TAG release-3.2.2
                             GIT_SHALLOW ON
                             EXCLUDE_FROM_ALL)
FetchContent_MakeAvailable(SDL_ttf)

# Add IMGUI
FetchContent_Declare(imgui GIT_REPOSITORY https://github.com/ocornut/imgui
                           GIT_TAG v1.92.9b
						   GIT_SHALLOW ON
						   EXCLUDE_FROM_ALL)
FetchContent_MakeAvailable(imgui)
configure_file(${CMAKE_CURRENT_SOURCE_DIR}/imconfig.h
               ${imgui_SOURCE_DIR}/imconfig.h COPYONLY)

# Add EnTT
FetchContent_Declare(EnTT GIT_REPOSITORY https://github.com/skypjack/entt
                          GIT_TAG v4.0.0
                          GIT_SHALLOW ON
                          EXCLUDE_FROM_ALL)
FetchContent_MakeAvailable(EnTT)

# =================================================================================================
# Add IMGUI as library

add_library(imgui)

target_include_directories(imgui PUBLIC ${imgui_SOURCE_DIR}
                                        ${imgui_SOURCE_DIR}/backends
                                        ${imgui_SOURCE_DIR}/misc/freetype
                                        ${SOURCE_DIR}) # for common/math/vec2.h

target_sources(imgui PUBLIC ${imgui_SOURCE_DIR}/imgui.cpp
                            ${imgui_SOURCE_DIR}/imgui_demo.cpp
                            ${imgui_SOURCE_DIR}/imgui_draw.cpp
                            ${imgui_SOURCE_DIR}/imgui_tables.cpp
                            ${imgui_SOURCE_DIR}/imgui_widgets.cpp
                            ${imgui_SOURCE_DIR}/backends/imgui_impl_sdl3.cpp
                            ${imgui_SOURCE_DIR}/backends/imgui_impl_sdlrenderer3.cpp
							${imgui_SOURCE_DIR}/misc/freetype/imgui_freetype.cpp)

target_link_libraries(imgui PUBLIC SDL3::SDL3 freetype)
target_compile_definitions(imgui PUBLIC IMGUI_ENABLE_FREETYPE IMGUI_DEFINE_MATH_OPERATORS)

# =================================================================================================

set(LIBRARIES SDL3::SDL3
              SDL3_ttf::SDL3_ttf
              imgui
              EnTT::EnTT)
              
# =================================================================================================

add_executable(${PROJECT_NAME} ${SOURCE_FILES})
target_include_directories(${PROJECT_NAME} PRIVATE ${SOURCE_DIR})
target_link_libraries(${PROJECT_NAME} PRIVATE ${LIBRARIES})
target_precompile_headers(${PROJECT_NAME} PRIVATE ${SOURCE_DIR}/pch.h)

# Build as GUI application on Windows
if (WIN32)
    # set_target_properties(${PROJECT_NAME} PROPERTIES WIN32_EXECUTABLE TRUE)
endif()

# Copy resources to executable directory
file(COPY resources/ DESTINATION ${CMAKE_RUNTIME_OUTPUT_DIRECTORY})

# =================================================================================================
