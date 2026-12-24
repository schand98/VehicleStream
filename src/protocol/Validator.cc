#include "protocol/Validator.h"

#include <cstdint>

using namespace std;

// 메시지 길이 검사
bool validateMessageLength(size_t length)
{
    return length == VEHICLE_STATUS_SIZE;
}


namespace
{
    bool validateVehicleId(uint32_t vehicleId)
    {
        return vehicleId >= 1 && vehicleId <= 100000;
    }

    bool validateSessionId(uint32_t sessionId)
    {
        return sessionId != 0;
    }

    bool validateSequenceNumber(uint32_t sequenceNumber)
    {
        return sequenceNumber != 0;
    }

    bool validatePosition(int32_t position)
    {
        return position >= -10000000 && position <= 10000000;
    }

    bool validateVelocity(uint16_t velocity)
    {
        return velocity <= 30000;
    }

    bool validateAcceleration(int16_t acceleration)
    {
        return acceleration >= -2000 && acceleration <= 2000;
    }

    bool validateHeading(uint16_t heading)
    {
        return heading <= 35999;
    }
}


ValidationResult validateVehicleStatus(const VehicleStatus& status)
{
    if (!validateVehicleId(status.vehicleId))
    {
        return ValidationResult::InvalidVehicleId;
    }

    if (!validateSessionId(status.sessionId))
    {
        return ValidationResult::InvalidSessionId;
    }

    if (!validateSequenceNumber(status.sequenceNumber))
    {
        return ValidationResult::InvalidSequenceNumber;
    }

    if (!validatePosition(status.positionX))
    {
        return ValidationResult::InvalidPositionX;
    }

    if (!validatePosition(status.positionY))
    {
        return ValidationResult::InvalidPositionY;
    }

    if (!validateVelocity(status.velocity))
    {
        return ValidationResult::InvalidVelocity;
    }

    if (!validateAcceleration(status.acceleration))
    {
        return ValidationResult::InvalidAcceleration;
    }

    if (!validateHeading(status.heading))
    {
        return ValidationResult::InvalidHeading;
    }

    return ValidationResult::Success;
}


const char* validationResultName(ValidationResult result)
{
    switch (result)
    {
        case ValidationResult::Success:
            return "Success";

        case ValidationResult::InvalidLength:
            return "InvalidLength";

        case ValidationResult::InvalidVehicleId:
            return "InvalidVehicleId";

        case ValidationResult::InvalidSessionId:
            return "InvalidSessionId";

        case ValidationResult::InvalidSequenceNumber:
            return "InvalidSequenceNumber";

        case ValidationResult::InvalidPositionX:
            return "InvalidPositionX";

        case ValidationResult::InvalidPositionY:
            return "InvalidPositionY";

        case ValidationResult::InvalidVelocity:
            return "InvalidVelocity";

        case ValidationResult::InvalidAcceleration:
            return "InvalidAcceleration";

        case ValidationResult::InvalidHeading:
            return "InvalidHeading";
    }

    return "Unknown";
}