#pragma once

#include <cstddef>
#include <cstdint>

#include "protocol/VehicleStatus.h"

bool serializeVehicleStatus(
    const VehicleStatus& status,
    std::uint8_t* buffer,
    std::size_t capacity,
    std::size_t& writtenSize);