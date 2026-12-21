#pragma once

#include <cstddef>
#include <cstdint>

inline constexpr std::size_t VEHICLE_STATUS_SIZE = 34;

struct VehicleStatus
{
    std::uint32_t vehicleId;
    std::uint32_t sessionId;
    std::uint32_t sequenceNumber;

    std::uint64_t timestamp;

    std::int32_t positionX;
    std::int32_t positionY;

    std::uint16_t velocity;
    std::int16_t acceleration;
    std::uint16_t heading;
};