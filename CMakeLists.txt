# ========================================================================================

cmake_minimum_required(VERSION 3.30)
project(Starwright)
include(FetchContent)

# Build Config
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(BUILD_SHARED_LIBS OFF)

if (MSVC)
    set(CMAKE_CXX_FLAGS_DEBUG "${CMAKE_CXX_FLAGS_DEBUG} /DDEBUG")
    set(CMAKE_CXX_FLAGS_RELEASE "/O2")
else()
    set(CMAKE_CXX_FLAGS_DEBUG "${CMAKE_CXX_FLAGS_DEBUG} -DDEBUG")
    set(CMAKE_CXX_FLAGS_RELEASE "-O3")
endif()

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR})

# ========================================================================================

set(SOURCE_DIR source)
file(GLOB_RECURSE SOURCE_FILES ${SOURCE_DIR}/*.cpp)

# ========================================================================================

# Add SDL
FetchContent_Declare(SDL3 GIT_REPOSITORY https://github.com/libsdl-org/SDL
                          GIT_TAG release-3.4.0
                          GIT_SHALLOW ON
                          EXCLUDE_FROM_ALL)
FetchContent_MakeAvailable(SDL3)

# Add SDL_ttf
FetchContent_Declare(SDL_ttf GIT_REPOSITORY https://github.com/libsdl-org/SDL_ttf
                             GIT_TAG release-3.2.2
                             GIT_SHALLOW ON
                             EXCLUDE_FROM_ALL)
FetchContent_MakeAvailable(SDL_ttf)

# Add TGUI
set(TGUI_BACKEND SDL_RENDERER)
FetchContent_Declare(TGUI GIT_REPOSITORY https://github.com/texus/TGUI
                          GIT_TAG b65ea7e56d3de54ab010f5481e1915e445b274b7
						  GIT_SHALLOW ON
						  EXCLUDE_FROM_ALL)
FetchContent_MakeAvailable(TGUI)

# Add extendlib
FetchContent_Declare(exl GIT_REPOSITORY https://github.com/pchen2215/extendlib
                         GIT_TAG 0afeeee387e3dbccb84eba72ccf07006d9a776d7
						 GIT_SHALLOW ON
						 EXCLUDE_FROM_ALL)
FetchContent_MakeAvailable(exl)

# ========================================================================================

set(LIBRARIES SDL3::SDL3
              SDL3_ttf::SDL3_ttf
              TGUI::TGUI
              exl)
              
# ========================================================================================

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

# ========================================================================================
