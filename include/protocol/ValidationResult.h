#pragma once

enum class ValidationResult
{
    Success,
    InvalidLength,
    InvalidVehicleId,
    InvalidSessionId,
    InvalidSequenceNumber,
    InvalidPositionX,
    InvalidPositionY,
    InvalidVelocity,
    InvalidAcceleration,
    InvalidHeading
};