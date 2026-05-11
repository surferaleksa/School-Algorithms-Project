cmake_minimum_required(VERSION 4.0)
project(asp2domaci2)

set(CMAKE_CXX_STANDARD 20)

add_executable(asp2domaci2 main.cpp
        Node.cpp
        Node.h
        Tree234.cpp
        Tree234.h
        Process.cpp
        Process.h)
