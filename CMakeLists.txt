cmake_minimum_required(VERSION 3.15)
project(AuraSearch VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(${CMAKE_CURRENT_SOURCE_DIR}/include)
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/third_party)

find_package(Threads REQUIRED)

add_library(core_ranker
    src/index/DocumentStore.cpp
    src/index/InvertedIndex.cpp
    src/ranker/BM25Scorer.cpp
    src/ranker/VectorMatcher.cpp
    src/network/QueryServer.cpp
)

add_executable(AuraSearch src/main.cpp)

# Link the core library AND system threads for the web server
target_link_libraries(AuraSearch PRIVATE core_ranker Threads::Threads)