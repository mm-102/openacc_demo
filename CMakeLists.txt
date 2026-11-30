cmake_minimum_required(VERSION 3.25)
include(FetchContent)
project(OpenAccDemo LANGUAGES C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

fetchcontent_declare(Stb
    GIT_REPOSITORY https://github.com/nothings/stb.git
    GIT_TAG master
    GIT_SHALLOW TRUE
    UPDATE_DISCONNECTED TRUE
    SYSTEM
)
fetchcontent_makeavailable(Stb)
include_directories(${stb_SOURCE_DIR})

find_package(OpenACC COMPONENTS C REQUIRED)

file(GLOB C_SOURCES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/src/*.c")
foreach(src_file IN LISTS C_SOURCES)
get_filename_component(targetName ${src_file} NAME_WE)
  message(STATUS "Registerd target: ${targetName}")
  add_executable(${targetName} ${src_file})
  target_link_libraries(${targetName} PRIVATE OpenACC::OpenACC_C)
endforeach()
