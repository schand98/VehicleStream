#include "protocol/Validator.h"
#include <gtest/gtest.h>
#include <ostream>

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


    struct FieldCase
    {
        const char* name;

        void (*change)(VehicleStatus&);

        ValidationResult expected;
    
    };

    void PrintTo(const FieldCase& test, std::ostream* out)
    {
        *out << test.name;
    }

    class FieldBoundaryTest : public ::testing::TestWithParam<FieldCase>
    {
    };

    TEST_P(FieldBoundaryTest, ValidatesField)
    {
        const auto& test = GetParam();

        auto status = makeValidStatus();

        test.change(status);

        const auto actual = validateVehicleStatus(status);

        EXPECT_EQ(actual, test.expected)
            << "expected=" << validationResultName(test.expected)
            << ", actual=" << validationResultName(actual);
    }

    const FieldCase cases[] = {

        //Vehicle ID 0일때
        {
            "VehicleIdZero",
            [](VehicleStatus& s) { s.vehicleId = 0; },
            ValidationResult::InvalidVehicleId
        },

        //Vehicle ID 최댓값 초과
        {
            "VehicleIdAboveMax",
            [](VehicleStatus& s) { s.vehicleId = 100001; },
            ValidationResult::InvalidVehicleId
        },

        //Vehicle ID 최솟값
        {
            "VehicleIdMin",
            [](VehicleStatus& s) { s.vehicleId = 1; },
            ValidationResult::Success
        },

        //Vehicle ID 최댓값
        {
            "VehicleIdMax",
            [](VehicleStatus& s) { s.vehicleId = 100000; },
            ValidationResult::Success
        },

        //Session ID 0일 때
        {
            "SessionIdZero",
            [](VehicleStatus& s) { s.sessionId = 0; },
            ValidationResult::InvalidSessionId
        },

        //Session ID 정상일 때
        {
            "SessionIdNormal",
            [](VehicleStatus& s) { s.sessionId = 1; },
            ValidationResult::Success
        },

        //Sequence Number 0일 때
        {
            "SequenceNumberZero",
            [](VehicleStatus& s) { s.sequenceNumber = 0; },
            ValidationResult::InvalidSequenceNumber
        },

        //Sequence Number 정상일 때
        {
            "SequenceNumberNormal",
            [](VehicleStatus& s) { s.sequenceNumber = 1; },
            ValidationResult::Success
        },

        //Position X 최솟값 미만일 때
        {
            "PositionXUnderMin",
            [](VehicleStatus& s) { s.positionX = -10000001; },
            ValidationResult::InvalidPositionX
        },

        //Position X 최댓값 초과일 때
        {
            "PositionXAboveMax",
            [](VehicleStatus& s) { s.positionX = 10000001; },
            ValidationResult::InvalidPositionX
        },

        //Position X 최솟값
        {
            "PositionXMin",
            [](VehicleStatus& s) { s.positionX = -10000000; },
            ValidationResult::Success
        },

        //Position X 최댓값
        {
            "PositionXMax",
            [](VehicleStatus& s) { s.positionX = 10000000; },
            ValidationResult::Success
        },

        //Position Y 최솟값 미만일 때
        {
            "PositionYUnderMin",
            [](VehicleStatus& s) { s.positionY = -10000001; },
            ValidationResult::InvalidPositionY
        },

        //Position Y 최댓값 초과일 때
        {
            "PositionYAboveMax",
            [](VehicleStatus& s) { s.positionY = 10000001; },
            ValidationResult::InvalidPositionY
        },

        //Position Y 최솟값
        {
            "PositionYMin",
            [](VehicleStatus& s) { s.positionY = -10000000; },
            ValidationResult::Success
        },

        //Position Y 최댓값
        {
            "PositionYMax",
            [](VehicleStatus& s) { s.positionY = 10000000; },
            ValidationResult::Success
        },

        //Velocity 정상값
        {
            "VelocityNormal",
            [](VehicleStatus& s) { s.velocity = 0; },
            ValidationResult::Success
        },

        //Acceleration 최솟값 미만일 때
        {
            "AccelerationUnderMin",
            [](VehicleStatus& s) { s.acceleration = -2001; },
            ValidationResult::InvalidAcceleration
        },

        //Acceleration 최댓값 초과일 때
        {
            "AccelerationAboveMax",
            [](VehicleStatus& s) { s.acceleration = 2001; },
            ValidationResult::InvalidAcceleration
        },

        //Acceleration 최솟값
        {
            "AccelerationMin",
            [](VehicleStatus& s) { s.acceleration = -2000; },
            ValidationResult::Success
        },

        //Acceleration 최댓값
        {
            "AccelerationMax",
            [](VehicleStatus& s) { s.acceleration = 2000; },
            ValidationResult::Success
        },

        //Heading 비정상값
        {
            "HeadingAbnormal",
            [](VehicleStatus& s) { s.heading = 36000; },
            ValidationResult::InvalidHeading
        },

        //Heading 최솟값
        {
            "HeadingMin",
            [](VehicleStatus& s) { s.heading = 0; },
            ValidationResult::Success
        },

        //Heading 최댓값
        {
            "HeadingMax",
            [](VehicleStatus& s) { s.heading = 35999; },
            ValidationResult::Success
        },
    };

    INSTANTIATE_TEST_SUITE_P(
        Boundary,
        FieldBoundaryTest,
        ::testing::ValuesIn(cases),
        ::testing::PrintToStringParamName()
    );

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