cmake_minimum_required(VERSION 3.20)

project(VehicleStream LANGUAGES CXX)

#C++ 표준 설정
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

#컴파일 경고 옵션
add_compile_options(
    -Wall
    -Wextra
    -Wconversion
    -Wsign-conversion
)

#프로토콜 정적 라이브러리 생성
add_library(vehicle_protocol STATIC
    src/protocol/Serializer.cc
    src/protocol/Deserializer.cc
    src/protocol/Validator.cc
)

#헤더파일 경로 설정
target_include_directories(vehicle_protocol PUBLIC
    include
)

#테스트 실행 파일 생성
add_executable(serialization_test
    tests/serialization_test.cc
)

#프로토콜 라이브러리 연결
target_link_libraries(serialization_test PRIVATE
    vehicle_protocol
)

#테스트 등록
enable_testing()

add_test(
    NAME serialization_test
    COMMAND serialization_test
)

# GoogleTest 검색
find_package(GTest REQUIRED)

# GoogleTest 관련 CMake 기능 사용
include(GoogleTest)

# Validator 테스트 실행 파일 생성
add_executable(validator_test
    tests/validator_test.cc
)

# 라이브러리 연결
target_link_libraries(validator_test PRIVATE
    vehicle_protocol
    GTest::gtest_main
)

# 개별 테스트를 CTest에 등록
gtest_discover_tests(validator_test)

# Validator 테스트 결과 저장 경로
set(VALIDATOR_RESULT_DIR
    "${PROJECT_SOURCE_DIR}/results/gtest/validator"
)

# Validator 테스트 실행 및 JSON 보고서 생성
add_custom_target(validator_report

    COMMAND "${CMAKE_COMMAND}" -E make_directory
            "${VALIDATOR_RESULT_DIR}"

    COMMAND "$<TARGET_FILE:validator_test>"
            "--gtest_output=json:${VALIDATOR_RESULT_DIR}/latest.json"

    DEPENDS validator_test

    VERBATIM
)

add_executable(
    serializer_test
    tests/serializer_test.cc
)

target_link_libraries(
    serializer_test
    PRIVATE
    vehicle_protocol
    GTest::gtest_main
)

gtest_discover_tests(serializer_test)

# Serializer 테스트 결과 저장 경로
set(SERIALIZER_RESULT_DIR
    "${PROJECT_SOURCE_DIR}/results/gtest/serializer"
)

# Serializer 테스트 실행 및 JSON 보고서 생성
add_custom_target(serializer_report
    COMMAND "${CMAKE_COMMAND}" -E make_directory
            "${SERIALIZER_RESULT_DIR}"

    COMMAND "$<TARGET_FILE:serializer_test>"
            "--gtest_output=json:${SERIALIZER_RESULT_DIR}/latest.json"

    DEPENDS serializer_test
    VERBATIM
)

add_executable(
    deserializer_test
    tests/deserializer_test.cc
)

target_link_libraries(
    deserializer_test
    PRIVATE
    vehicle_protocol
    GTest::gtest_main
)

gtest_discover_tests(deserializer_test)

set(DESERIALIZER_RESULT_DIR
    "${PROJECT_SOURCE_DIR}/results/gtest/deserializer"
)

add_custom_target(deserializer_report
    COMMAND "${CMAKE_COMMAND}" -E make_directory
            "${DESERIALIZER_RESULT_DIR}"

    COMMAND "$<TARGET_FILE:deserializer_test>"
            "--gtest_output=json:${DESERIALIZER_RESULT_DIR}/latest.json"

    DEPENDS deserializer_test
    VERBATIM
)

