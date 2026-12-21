#include "protocol/Serializer.h"

#include <arpa/inet.h>
#include <endian.h>
#include <cstring>

using namespace std;

namespace
{
    //직렬화
    bool writeUint16(uint8_t* buffer, size_t capacity, size_t& offset, uint16_t value){

        //버퍼 남은 공간 확인
        if (offset > capacity || sizeof(value) > capacity - offset)
        {
            return false;
        }

        uint16_t networkValue = htons(value);

        memcpy(&buffer[offset], &networkValue, sizeof(networkValue));

        offset += sizeof(networkValue);

        return true;
    }

    bool writeUint32(uint8_t* buffer, size_t capacity, size_t& offset, uint32_t value){

        if (offset > capacity || sizeof(value) > capacity - offset)
        {
            return false;
        }

        uint32_t networkValue = htonl(value);

        memcpy(&buffer[offset], &networkValue, sizeof(networkValue));

        offset += sizeof(networkValue);

        return true;
    }

    bool writeUint64(uint8_t* buffer, size_t capacity, size_t& offset, uint64_t value){

        if (offset > capacity || sizeof(value) > capacity - offset)
        {
            return false;
        }

        uint64_t networkValue = htobe64(value);

        memcpy(&buffer[offset], &networkValue, sizeof(networkValue));

        offset += sizeof(networkValue);

        return true;    
    }
}

//직렬화
bool serializeVehicleStatus(const VehicleStatus& status, uint8_t* buffer, size_t capacity, size_t& writtenSize)
{
    writtenSize = 0;
    size_t offset = 0;
    // 버퍼 유효성 검사
    if (buffer == nullptr || capacity < VEHICLE_STATUS_SIZE)
    {
        return false;
    }

    // 차량 식별 정보 직렬화
    if (!writeUint32(buffer, capacity, offset, status.vehicleId) ||
        !writeUint32(buffer, capacity, offset, status.sessionId) ||
        !writeUint32(buffer, capacity, offset, status.sequenceNumber))
    {
        return false;
    }

    if (!writeUint64(buffer, capacity, offset, status.timestamp))
    {
        return false;
    }

    if (!writeUint32(buffer, capacity, offset, static_cast<uint32_t>(status.positionX)) ||
        !writeUint32(buffer, capacity, offset, static_cast<uint32_t>(status.positionY)))
    {
        return false;
    }

    if (!writeUint16(buffer, capacity, offset, status.velocity) ||
        !writeUint16(buffer, capacity, offset, static_cast<uint16_t>(status.acceleration)) ||
        !writeUint16(buffer, capacity, offset, status.heading))
    {
        return false;
    }

    if (offset != VEHICLE_STATUS_SIZE)
    {
        return false;
    }

    writtenSize = offset;

    return true;
}