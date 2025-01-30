cmake_minimum_required(VERSION 3.16)
project(ProjectGuidestar)

# Build Config
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED True)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if (MSVC)
	set(CMAKE_CXX_FLAGS_DEBUG "${CMAKE_CXX_FLAGS_DEBUG} /DDEBUG")
	set(CMAKE_CXX_FLAGS_RELEASE "/O2")
else()
	set(CMAKE_CXX_FLAGS_DEBUG "${CMAKE_CXX_FLAGS_DEBUG} -DDEBUG")
	set(CMAKE_CXX_FLAGS_RELEASE "-O3")
endif()

# Set directories
set(SOURCE_DIR "${CMAKE_SOURCE_DIR}/source")
set(LIBRARY_DIR "${CMAKE_SOURCE_DIR}/lib")
set(RESOURCES_DIR "${CMAKE_SOURCE_DIR}/resources")

# Find source files
set(SOURCE_FILES)
file(GLOB_RECURSE SOURCE_FILES "${SOURCE_DIR}/*.cpp")

set(LIB_SOURCE)

set(LIB_INCLUDE)

# Add executable
add_executable(${PROJECT_NAME} ${SOURCE_FILES} ${LIB_SOURCE})
target_include_directories(${PROJECT_NAME} PRIVATE ${SOURCE_DIR} ${LIB_INCLUDE})
target_link_libraries(${PROJECT_NAME} PRIVATE)
target_precompile_headers(${PROJECT_NAME} PRIVATE "${SOURCE_DIR}/pch.h")
