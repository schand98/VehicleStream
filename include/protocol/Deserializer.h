#pragma once

#include <cstddef>
#include <cstdint>

#include "protocol/VehicleStatus.h"

bool deserializeVehicleStatus(
    const std::uint8_t* buffer,
    std::size_t length,
    VehicleStatus& status);