#include "protocol/Deserializer.h"
#include "protocol/VehicleStatus.h"

#include <gtest/gtest.h>

#include <array>
#include <cstddef>
#include <cstdint>

namespace
{
    constexpr std::size_t kWireSize = 34;

    static_assert(VEHICLE_STATUS_SIZE == kWireSize);


    constexpr std::array<std::uint8_t, kWireSize + 1> kInput = {
        0x00, 0x00, 0x00, 0x64,  // Vehicle ID
        0x00, 0x00, 0x00, 0xC8,  // Session ID
        0x00, 0x00, 0x01, 0x2C,  // Sequence Number

        0x00, 0x00, 0x00, 0x00,  // Timestamp
        0x00, 0x0F, 0x42, 0x40,

        0xFF, 0xFF, 0xFC, 0x18,  // Position X
        0x00, 0x00, 0x09, 0xC4,  // Position Y

        0x04, 0xD2,              // Velocity
        0xFF, 0x06,              // Acceleration
        0x23, 0x28,              // Heading

        0xA5                     // 추가 바이트
    };

    class DeserializerTest : public ::testing::Test
    {
    protected:
        VehicleStatus status{};

        void SetUp() override
        {
            status.vehicleId = 1;
            status.sessionId = 2;
            status.sequenceNumber = 3;
            status.timestamp = 4;
            status.positionX = 5;
            status.positionY = 6;
            status.velocity = 7;
            status.acceleration = 8;
            status.heading = 9;
        }

        void expectStatus(const VehicleStatus& expected) const
        {
            EXPECT_EQ(status.vehicleId, expected.vehicleId);
            EXPECT_EQ(status.sessionId, expected.sessionId);
            EXPECT_EQ(status.sequenceNumber, expected.sequenceNumber);
            EXPECT_EQ(status.timestamp, expected.timestamp);
            EXPECT_EQ(status.positionX, expected.positionX);
            EXPECT_EQ(status.positionY, expected.positionY);
            EXPECT_EQ(status.velocity, expected.velocity);
            EXPECT_EQ(status.acceleration, expected.acceleration);
            EXPECT_EQ(status.heading, expected.heading);
        }
    };
  

    //33바이트 메시지 수신
    TEST_F(DeserializerTest, RejectsTruncatedMessage)
    {
        const auto before = status;

        const bool ok = deserializeVehicleStatus(
            kInput.data(),
            kWireSize - 1,
            status
        );
   
        EXPECT_FALSE(ok);

        expectStatus(before);
    }

    //34바이트 정상 메시지 수신할 떄
    TEST_F(DeserializerTest, AcceptsExactLength)
    {
        VehicleStatus expected{};

        expected.vehicleId = 100;
        expected.sessionId = 200;
        expected.sequenceNumber = 300;

        expected.timestamp = 1000000;

        expected.positionX = -1000;
        expected.positionY = 2500;

        expected.velocity = 1234;
        expected.acceleration = -250;
        expected.heading = 9000;

        const bool ok = deserializeVehicleStatus(
            kInput.data(),
            kWireSize,
            status
        );

        ASSERT_TRUE(ok);

        expectStatus(expected);
    }

    //35바이트 메시지 수신
    TEST_F(DeserializerTest, RejectsExtraByte)
    {
        const auto before = status;

        const bool ok = deserializeVehicleStatus(
            kInput.data(),
            kWireSize + 1,
            status
        );
   
        EXPECT_FALSE(ok);

        expectStatus(before);
    }

    //nullptr 입력 검사
    TEST_F(DeserializerTest, RejectsNullBuffer)
    {
        const auto before = status;

        const bool ok = deserializeVehicleStatus(
            nullptr,
            kWireSize,
            status
        );

        EXPECT_FALSE(ok);

        expectStatus(before);
    }
}