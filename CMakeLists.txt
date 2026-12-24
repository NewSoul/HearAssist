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
    function(add_hearassist_test test_name source_file)
        add_executable(${test_name} ${source_file})
        target_link_libraries(${test_name} PRIVATE hearassist_dsp)
        if(MSVC)
            target_compile_options(${test_name} PRIVATE /UNDEBUG)
        else()
            target_compile_options(${test_name} PRIVATE -UNDEBUG)
        endif()
        add_test(NAME ${test_name} COMMAND ${test_name})
    endfunction()

    add_hearassist_test(test_units tests/test_units.cpp)
    add_hearassist_test(test_half_gain tests/test_half_gain.cpp)
    add_hearassist_test(test_audiogram tests/test_audiogram.cpp)
    add_hearassist_test(test_nal_legacy tests/test_nal_legacy.cpp)
    add_hearassist_test(test_mosl_legacy tests/test_mosl_legacy.cpp)
    add_hearassist_test(test_legacy_wdrc tests/test_legacy_wdrc.cpp)
    add_hearassist_test(test_corrected_wdrc tests/test_corrected_wdrc.cpp)
    add_hearassist_test(test_rms_envelope tests/test_rms_envelope.cpp)
    add_hearassist_test(test_wav_io tests/test_wav_io.cpp)
    target_include_directories(test_wav_io PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/tools)
    add_hearassist_test(test_offline_dsp tests/test_offline_dsp.cpp)
    target_include_directories(test_offline_dsp PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/tools)
    add_hearassist_test(test_offline_frequency_response tests/test_offline_frequency_response.cpp)
    add_hearassist_test(test_snapshot_queue tests/test_snapshot_queue.cpp)
    target_include_directories(test_offline_frequency_response PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/tools)
    add_hearassist_test(test_signal_fixtures tests/test_signal_fixtures.cpp)
    add_hearassist_test(test_six_band_splitter tests/test_six_band_splitter.cpp)
    add_hearassist_test(test_stereo_multiband_processor tests/test_stereo_multiband_processor.cpp)
    target_include_directories(test_signal_fixtures PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/tools)
endif()
