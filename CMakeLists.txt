cmake_minimum_required(VERSION 3.10.0)
project(project3_gunderwood VERSION 0.1.0 LANGUAGES C CXX)

add_executable(simulate
    main.cpp
    Cache.cpp
    CacheSet.cpp
    CacheBlock.cpp
    Config.cpp
    TraceReader.cpp
    CacheSimulator.cpp
)