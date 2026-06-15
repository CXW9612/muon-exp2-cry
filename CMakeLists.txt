cmake_minimum_required(VERSION 3.16)
project(MuonExp2)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# ── Options ──
option(MUONEXP2_VIS_ONLY "Build for interactive visualization only (no ROOT output)" OFF)

find_package(Geant4 REQUIRED ui_all vis_all)
find_package(nlohmann_json REQUIRED)

# CRY cosmic-ray library
add_subdirectory(cry)
include_directories(cry/src)
link_directories(cry/lib)
add_compile_definitions(CRY_DATA="${CMAKE_SOURCE_DIR}/cry/data")

if(NOT MUONEXP2_VIS_ONLY)
    # Simulation mode: use ROOT for output
    find_package(ROOT REQUIRED)
    include("${ROOT_DIR}/ROOTUseFile.cmake")
else()
    # Visualization mode: no ROOT, set VIS_ONLY define
    message(STATUS "VIS_ONLY mode: skipping ROOT, no analysis output")
    add_compile_definitions(MUONEXP2_VIS_ONLY)
endif()

include(${Geant4_USE_FILE})
include_directories(${PROJECT_SOURCE_DIR}/include)

file(GLOB SOURCES CONFIGURE_DEPENDS "src/*.cc" "src/*.cpp")

add_executable(muon_exp2 src/main.cc ${SOURCES})
target_link_libraries(muon_exp2
    ${Geant4_LIBRARIES}
    nlohmann_json::nlohmann_json
    CRY
)
if(NOT MUONEXP2_VIS_ONLY)
    target_link_libraries(muon_exp2 ${ROOT_LIBRARIES})
endif()

if(CMAKE_BUILD_TYPE STREQUAL "Debug")
    target_compile_options(muon_exp2 PRIVATE -g -O0 -Wall)
else()
    target_compile_options(muon_exp2 PRIVATE -O3 -Wall)
endif()

# Copy macros to build dir
foreach(_macro_file run.json init_vis.mac)
    configure_file(
        ${CMAKE_SOURCE_DIR}/macros/${_macro_file}
        ${CMAKE_BINARY_DIR}/macros/${_macro_file}
        COPYONLY
    )
endforeach()
