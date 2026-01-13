cmake_minimum_required(VERSION 3.17)

project(rntuple_reader_tool VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_POSITION_INDEPENDENT_CODE ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)

option(RNTUPLE_READER_WARNINGS_AS_ERRORS "Treat warnings as errors" OFF)
option(RNTUPLE_READER_ENABLE_IPO "Enable interprocedural optimization (LTO) if available" OFF)

find_package(ROOT REQUIRED COMPONENTS ROOTNTuple)

function(rntuple_reader_set_warnings target)
  if(MSVC)
    target_compile_options(${target} PRIVATE /W4 /permissive-)
  else()
    target_compile_options(${target} PRIVATE -Wall -Wextra -Wpedantic)
    if(RNTUPLE_READER_WARNINGS_AS_ERRORS)
      target_compile_options(${target} PRIVATE -Werror)
    endif()
  endif()
endfunction()

function(rntuple_reader_enable_ipo target)
  if(RNTUPLE_READER_ENABLE_IPO)
    include(CheckIPOSupported)
    check_ipo_supported(RESULT ipo_supported OUTPUT ipo_msg)
    if(ipo_supported)
      set_property(TARGET ${target} PROPERTY INTERPROCEDURAL_OPTIMIZATION TRUE)
    else()
      message(WARNING "IPO requested but not supported: ${ipo_msg}")
    endif()
  endif()
endfunction()

file(GLOB_RECURSE TOOL_SOURCES CONFIGURE_DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp)

add_executable(rntuple_reader ${TOOL_SOURCES})
target_include_directories(rntuple_reader PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(rntuple_reader PRIVATE ROOT::ROOTNTuple)
rntuple_reader_set_warnings(rntuple_reader)
rntuple_reader_enable_ipo(rntuple_reader)

install(TARGETS rntuple_reader RUNTIME DESTINATION bin)
