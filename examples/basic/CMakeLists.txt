cmake_minimum_required(VERSION 3.20)

project(RomMBasicExample LANGUAGES C CXX)

find_package(RomM 1.0 CONFIG REQUIRED)

add_executable(romm_example main.c)
target_link_libraries(romm_example PRIVATE RomM::romm)
