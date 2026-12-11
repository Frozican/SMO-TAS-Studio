cmake_minimum_required(VERSION 3.20)
project(SmoTasStudioCore VERSION 0.2.0 LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
add_library(smo_tas_core
  src/tas/Timeline.cpp
  src/tas/Project.cpp
  src/tas/Recorder.cpp
  src/tas/Playback.cpp
  src/ui/Overlay.cpp
  src/runtime/RuntimeBridge.cpp
)
target_include_directories(smo_tas_core PUBLIC include)
if(MSVC)
  target_compile_options(smo_tas_core PRIVATE /W4 /permissive-)
else()
  target_compile_options(smo_tas_core PRIVATE -Wall -Wextra -Wpedantic -Wconversion)
endif()
enable_testing()
add_executable(smo_tas_tests tests/TasCoreTests.cpp)
target_link_libraries(smo_tas_tests PRIVATE smo_tas_core)
add_test(NAME smo_tas_tests COMMAND smo_tas_tests)
add_executable(smo_tas_overlay_tests tests/OverlayTests.cpp)
target_link_libraries(smo_tas_overlay_tests PRIVATE smo_tas_core)
add_test(NAME smo_tas_overlay_tests COMMAND smo_tas_overlay_tests)
add_executable(smo_tas_runtime_bridge_tests tests/RuntimeBridgeTests.cpp)
target_link_libraries(smo_tas_runtime_bridge_tests PRIVATE smo_tas_core)
add_test(NAME smo_tas_runtime_bridge_tests COMMAND smo_tas_runtime_bridge_tests)
