#include "protocol/Serializer.h"
#include "protocol/VehicleStatus.h"

#include <gtest/gtest.h>

#include <array>
#include <cstddef>
#include <cstdint>

namespace
{
    constexpr std::size_t kWireSize = 34;

    static_assert(VEHICLE_STATUS_SIZE == kWireSize);

    constexpr std::uint8_t kMarker = 0xA5;

    constexpr std::array<std::uint8_t, kWireSize> kGolden = {
        0x00, 0x00, 0x00, 0x64,  // Vehicle ID
        0x00, 0x00, 0x00, 0xC8,  // Session ID
        0x00, 0x00, 0x01, 0x2C,  // Sequence Number

        0x00, 0x00, 0x00, 0x00,  // Timestamp
        0x00, 0x0F, 0x42, 0x40,

        0xFF, 0xFF, 0xFC, 0x18,  // Position X
        0x00, 0x00, 0x09, 0xC4,  // Position Y

        0x04, 0xD2,              // Velocity
        0xFF, 0x06,              // Acceleration
        0x23, 0x28               // Heading
    };

    class SerializerTest : public ::testing::Test
    {
        protected:
        VehicleStatus status{};

        std::array<std::uint8_t, kWireSize + 2> buffer{};

        std::size_t writtenSize = 99;

        void SetUp() override
        {
            status.vehicleId = 100;
            status.sessionId = 200;
            status.sequenceNumber = 300;

            status.timestamp = 1000000;

            status.positionX = -1000;
            status.positionY = 2500;

            status.velocity = 1234;
            status.acceleration = -250;
            status.heading = 9000;

            buffer.fill(kMarker);
        }

        void expectCorrectOutput() const
        {
            EXPECT_EQ(writtenSize, kWireSize);

            for (std::size_t i = 0; i < kWireSize; ++i)
            {
                EXPECT_EQ(buffer[i], kGolden[i])
                    << "offset=" << i;
            }

            EXPECT_EQ(buffer[kWireSize], kMarker);
            EXPECT_EQ(buffer[kWireSize + 1], kMarker);
        }
    };

    //버퍼의 용량이 부족할 때
    TEST_F(SerializerTest, RejectsOneByteShortWithoutWriting)
    {
        //여기서도 AAA구조의 Test
        const auto before = buffer;

        const bool ok = serializeVehicleStatus(
            status,
            buffer.data(),
            kWireSize - 1,
            writtenSize
        );

        EXPECT_FALSE(ok);
        EXPECT_EQ(writtenSize, 0u);
        EXPECT_EQ(buffer, before);
    }

    // 버퍼 용량이 정확히 34바이트인 경우
    TEST_F(SerializerTest, AcceptsExactCapacity)
    {
        const bool ok = serializeVehicleStatus(
            status,
            buffer.data(),
            kWireSize,
            writtenSize
        );

        ASSERT_TRUE(ok);

        expectCorrectOutput();
    }

    // 버퍼 용량이 35바이트인 경우
    TEST_F(SerializerTest, LeavesSpareByteUntouched)
    {
        const bool ok = serializeVehicleStatus(
            status,
            buffer.data(),
            kWireSize + 1,
            writtenSize
        );

        ASSERT_TRUE(ok);

        expectCorrectOutput();
    }
}