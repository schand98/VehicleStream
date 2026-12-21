#include "protocol/Deserializer.h"
#include "protocol/Validator.h"

#include <arpa/inet.h>
#include <endian.h>
#include <cstring>

using namespace std;

namespace
{
    //역직렬화
    bool readUint16(const uint8_t* buffer, size_t length, size_t& offset, uint16_t& value)
    {
        
        if (offset > length || sizeof(value) > length - offset)
        {
            return false;
        }

        uint16_t networkValue;

        memcpy(&networkValue, &buffer[offset], sizeof(networkValue));

        value = ntohs(networkValue);

        offset += sizeof(networkValue);

        return true;
    }

    bool readUint32(const uint8_t* buffer, size_t length, size_t& offset, uint32_t& value)
    {
        
        if (offset > length || sizeof(value) > length - offset)
        {
            return false;
        }

        uint32_t networkValue;

        memcpy(&networkValue, &buffer[offset], sizeof(networkValue));

        value = ntohl(networkValue);

        offset += sizeof(networkValue);

        return true;
    }

    bool readUint64(const uint8_t* buffer, size_t length, size_t& offset, uint64_t& value)
    {
        
        if (offset > length || sizeof(value) > length - offset)
        {
            return false;
        }

        uint64_t networkValue;

        memcpy(&networkValue, &buffer[offset], sizeof(networkValue));

        value = be64toh(networkValue);

        offset += sizeof(networkValue);

        return true;
    }

    bool readInt16(const uint8_t* buffer, size_t length, size_t& offset, int16_t& value)
    {
        uint16_t rawValue;

        if (!readUint16(buffer, length, offset, rawValue)) //위에서 작성한 readUint16 재사용
        {
            return false;
        }

        memcpy(&value, &rawValue, sizeof(value));

        return true;
    }

    bool readInt32(const uint8_t* buffer, size_t length, size_t& offset, int32_t& value)
    {
        uint32_t rawValue;

        if (!readUint32(buffer, length, offset, rawValue)) //여기도 위에서 작성한 readUint32 재사용
        {
            return false;
        }

        memcpy(&value, &rawValue, sizeof(value));

        return true;
    }
}

//역직렬화
bool deserializeVehicleStatus(const uint8_t* buffer, size_t length, VehicleStatus& status)
{
    size_t offset = 0;
    if (buffer == nullptr || !validateMessageLength(length))
    {
        return false;
    }

    VehicleStatus tempStatus{};
    if (!readUint32(buffer, length, offset, tempStatus.vehicleId) ||
        !readUint32(buffer, length, offset, tempStatus.sessionId) ||
        !readUint32(buffer, length, offset, tempStatus.sequenceNumber))
    {
        return false;
    }

    if (!readUint64(buffer, length, offset, tempStatus.timestamp))
    {
        return false;
    }

    if (!readInt32(buffer, length, offset, tempStatus.positionX) ||
        !readInt32(buffer, length, offset, tempStatus.positionY))
    {
        return false;
    }

    if (!readUint16(buffer, length, offset, tempStatus.velocity))
    {
        return false;
    }

    if (!readInt16(buffer, length, offset, tempStatus.acceleration))
    {
        return false;
    }

    if (!readUint16(buffer, length, offset, tempStatus.heading))
    {
        return false;
    }


    if (offset != length)
    {
        return false;
    }

    status = tempStatus;

    return true;
}
