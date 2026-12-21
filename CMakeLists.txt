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