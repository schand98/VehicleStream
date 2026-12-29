cmake_minimum_required(VERSION 3.20)

project(VehicleStream LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_compile_options(
    -Wall
    -Wextra
    -Wconversion
    -Wsign-conversion
)

add_library(vehicle_protocol STATIC
    src/protocol/Serializer.cc
    src/protocol/Deserializer.cc
    src/protocol/Validator.cc
)

target_include_directories(vehicle_protocol PUBLIC
    include
)

add_executable(serialization_test
    tests/serialization_test.cc
)

target_link_libraries(serialization_test PRIVATE
    vehicle_protocol
)

enable_testing()

add_test(
    NAME serialization_test
    COMMAND serialization_test
)

find_package(GTest REQUIRED)

include(GoogleTest)

function(add_protocol_test module)

    set(test_target "${module}_test")

    set(report_target "${module}_report")

    set(result_dir "${PROJECT_SOURCE_DIR}/results/gtest/${module}")

    add_executable(
        ${test_target}
        "tests/${test_target}.cc"
    )

    target_link_libraries(
        ${test_target}
        PRIVATE
        vehicle_protocol
        GTest::gtest_main
    )

    gtest_discover_tests(${test_target})

    add_custom_target(${report_target}

        COMMAND "${CMAKE_COMMAND}" -E make_directory
                "${result_dir}"

        COMMAND "$<TARGET_FILE:${test_target}>"
                "--gtest_output=json:${result_dir}/latest.json"

        DEPENDS ${test_target}

        VERBATIM
    )

endfunction()

add_protocol_test(validator)
add_protocol_test(serializer)
add_protocol_test(deserializer)
add_protocol_test(udp_integration)

#UDP 수신 프로그램 생성
add_executable(udp_receiver
    src/network/udp_receiver.cc
)

target_link_libraries(udp_receiver PRIVATE
    vehicle_protocol
)

#UDP 송신 프로그램 생성
add_executable(udp_sender
    src/network/udp_sender.cc
)

target_link_libraries(udp_sender PRIVATE
    vehicle_protocol
)