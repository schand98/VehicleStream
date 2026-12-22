#include "protocol/Validator.h"
#include <gtest/gtest.h>

namespace
{
    // 정상 차량 상태 데이터 생성
    VehicleStatus makeValidStatus()
    {
        VehicleStatus status{};

        status.vehicleId = 100;
        status.sessionId = 200;
        status.sequenceNumber = 300;

        status.timestamp = 1000000;

        status.positionX = -1000;
        status.positionY = 2500;

        status.velocity = 1234;
        status.acceleration = -250;
        status.heading = 9000;

        return status;
    }

    // 속도 최댓값 검사
    TEST(VehicleStatusTest, AcceptsMaxVelocity) 
    //테스트 작성 구조는 AAA패턴
    //Arrange, Act, Assert로 각각 테스트 데이터 준비, 검증 대상 함수 실행, 실행 결과 검증이다
    {
        auto status = makeValidStatus();

        status.velocity = 30000;

        EXPECT_EQ(validateVehicleStatus(status),
                  ValidationResult::Success);
    }

    // 속도 최댓값 초과 검사
    TEST(VehicleStatusTest, RejectsVelocityAboveMax)
    {
        auto status = makeValidStatus();

        status.velocity = 30001;

        EXPECT_EQ(validateVehicleStatus(status),
                  ValidationResult::InvalidVelocity);
    }
}