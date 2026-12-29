#pragma once

#include "protocol/VehicleStatus.h"

inline bool compareVehicleStatus(const VehicleStatus& original, const VehicleStatus& received)
{
    if (original.vehicleId != received.vehicleId)
    {
        return false;
    }

    if (original.sessionId != received.sessionId)
    {
        return false;
    }

    if (original.sequenceNumber != received.sequenceNumber)
    {
        return false;
    }

    if (original.timestamp != received.timestamp)
    {
        return false;
    }

    if (original.positionX != received.positionX)
    {
        return false;
    }

    if (original.positionY != received.positionY)
    {
        return false;
    }

    if (original.velocity != received.velocity)
    {
        return false;
    }

    if (original.acceleration != received.acceleration)
    {
        return false;
    }

    if (original.heading != received.heading)
    {
        return false;
    }

    return true;
}