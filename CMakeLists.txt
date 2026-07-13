cmake_minimum_required(VERSION 3.20)
project(TranslatorPoly LANGUAGES CXX)

set(CMAKE_UTF_8 ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(WIN32)
  message(STATUS "Tip: if build fails with garbled paths, use a project path with only Latin letters (e.g. C:\\TranslatorPoly)")
endif()

include_directories(include)

set(SOURCES
    src/main.cpp
    src/Deg.cpp
    src/Polynomial.cpp
    src/PolyLexer.cpp
    src/PolyParser.cpp
)

add_executable(TranslatorPoly ${SOURCES})
