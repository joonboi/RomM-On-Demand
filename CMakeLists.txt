cmake_minimum_required(VERSION 3.20)

project(
    RomMOnDemand
    VERSION 1.0.0
    LANGUAGES C CXX
)

set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(BUILD_SHARED_LIBS "Build shared libraries" ON)

include(GNUInstallDirs)
include(CMakePackageConfigHelpers)

find_package(CURL 7.85 REQUIRED)
find_package(SQLite3 REQUIRED)
if(TARGET SQLite3::SQLite3)
    set(ROMM_SQLITE_TARGET SQLite3::SQLite3)
else()
    set(ROMM_SQLITE_TARGET SQLite::SQLite3)
endif()
find_package(OpenSSL REQUIRED)
find_package(nlohmann_json CONFIG REQUIRED)
find_package(Threads REQUIRED)

add_library(
    romm_http OBJECT
    src/http.cpp
    src/romm_api.cpp
    src/settings.cpp
    src/storage.cpp
    src/credentials.cpp
    src/protocol.cpp
    src/connection.cpp
    src/catalog.cpp
    src/catalog_sync.cpp
    src/streaming.cpp
)

target_link_libraries(
    romm_http PUBLIC
    CURL::libcurl
    ${ROMM_SQLITE_TARGET}
    OpenSSL::Crypto
    Threads::Threads
    nlohmann_json::nlohmann_json
)

set_target_properties(
    romm_http PROPERTIES
    POSITION_INDEPENDENT_CODE ON
    CXX_VISIBILITY_PRESET hidden
    VISIBILITY_INLINES_HIDDEN YES
)

add_library(romm src/version.cpp src/engine.cpp)

if(WIN32)
    target_compile_definitions(romm_http PUBLIC NOMINMAX)
    target_compile_definitions(romm PRIVATE NOMINMAX)
endif()

target_sources(romm PRIVATE $<TARGET_OBJECTS:romm_http>)
target_link_libraries(romm PRIVATE CURL::libcurl ${ROMM_SQLITE_TARGET} OpenSSL::Crypto Threads::Threads nlohmann_json::nlohmann_json)

add_library(RomM::romm ALIAS romm)

target_include_directories(
    romm PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
)

set_target_properties(
    romm PROPERTIES
    VERSION ${PROJECT_VERSION}
    SOVERSION 1
    CXX_VISIBILITY_PRESET hidden
    VISIBILITY_INLINES_HIDDEN YES
    POSITION_INDEPENDENT_CODE ON
)

if(BUILD_SHARED_LIBS)
    target_compile_definitions(
        romm
        PUBLIC ROMM_SHARED
        PRIVATE ROMM_BUILDING_LIBRARY
    )
endif()

if(BUILD_SHARED_LIBS AND CMAKE_SYSTEM_NAME STREQUAL "Linux")
    target_link_options(
        romm PRIVATE
        "LINKER:--version-script=${CMAKE_CURRENT_SOURCE_DIR}/src/exports.map"
    )

    set_property(
        TARGET romm APPEND PROPERTY
        LINK_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/src/exports.map"
    )
elseif(BUILD_SHARED_LIBS AND APPLE)
    target_link_options(romm PRIVATE "LINKER:-exported_symbol,_romm_*")
endif()

if(MSVC)
    target_compile_options(romm PRIVATE /W4)
else()
    target_compile_options(
        romm PRIVATE
        -Wall -Wextra -Wpedantic
    )
endif()

install(
    TARGETS romm
    EXPORT RomMTargets
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

install(
    DIRECTORY include/
    DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
)

set(ROMM_PACKAGE_DIR "${CMAKE_INSTALL_LIBDIR}/cmake/RomM")
configure_package_config_file(
    cmake/RomMConfig.cmake.in
    "${CMAKE_CURRENT_BINARY_DIR}/RomMConfig.cmake"
    INSTALL_DESTINATION "${ROMM_PACKAGE_DIR}"
)
write_basic_package_version_file(
    "${CMAKE_CURRENT_BINARY_DIR}/RomMConfigVersion.cmake"
    VERSION ${PROJECT_VERSION}
    COMPATIBILITY SameMinorVersion
)
install(EXPORT RomMTargets NAMESPACE RomM:: DESTINATION "${ROMM_PACKAGE_DIR}")
install(FILES
    "${CMAKE_CURRENT_BINARY_DIR}/RomMConfig.cmake"
    "${CMAKE_CURRENT_BINARY_DIR}/RomMConfigVersion.cmake"
    DESTINATION "${ROMM_PACKAGE_DIR}"
)
