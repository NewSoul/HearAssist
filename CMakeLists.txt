cmake_minimum_required(VERSION 3.20)

project(HearAssistDSP
    VERSION 0.1.0
    DESCRIPTION "Portable DSP core for HearAssist"
    LANGUAGES CXX
)

add_library(hearassist_dsp INTERFACE)
target_include_directories(hearassist_dsp INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
)
target_compile_features(hearassist_dsp INTERFACE cxx_std_17)

include(CTest)
if(BUILD_TESTING)
    add_executable(hearassist_dsp_tests
        tests/test_units.cpp
        tests/test_half_gain.cpp
    )
    target_link_libraries(hearassist_dsp_tests PRIVATE hearassist_dsp)
    add_test(NAME hearassist_dsp_tests COMMAND hearassist_dsp_tests)
endif()
