#include "protocol/VehicleStatus.h"
#include "protocol/Serializer.h"
#include "protocol/Deserializer.h"
#include "protocol/Validator.h"

#include <iostream>
#include <cstdint>
#include <cstddef>
#include <cstring>

using namespace std;


//정상 테스트 데이터에 해당하는 예상 바이트 배열
const uint8_t expectedBuffer[] = {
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



//원본 데이터와 복원 데이터 비교 Rount trip test
bool compareVehicleStatus(const VehicleStatus& original, const VehicleStatus& received)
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


int main()
{
    //임의로 가정한 값들
    size_t writtenSize = 0;
    uint8_t buffer[VEHICLE_STATUS_SIZE] = {};

    //송신 데이터 변수 0으로 초기화
    VehicleStatus sendStatus{};

    //사전에 정의된 값으로 초기화
    sendStatus.vehicleId = 100;
    sendStatus.sessionId = 200;
    sendStatus.sequenceNumber = 300;

    sendStatus.timestamp = 1000000;

    sendStatus.positionX = -1000;
    sendStatus.positionY = 2500;

    sendStatus.velocity = 1234;
    sendStatus.acceleration = -250;
    sendStatus.heading = 9000;


    // 직렬화
    if (!serializeVehicleStatus(sendStatus, buffer, sizeof(buffer), writtenSize))
    {
        cerr << "Serialization failed" << endl;
        return 1;
    }

    bool goldenPassed = ((writtenSize == sizeof(expectedBuffer)) && (memcmp(buffer, expectedBuffer, writtenSize) == 0));
    if (goldenPassed)
    {
        cout << "Golden vector test passed" << endl;
    }
    else
    {
        cout << "Golden vector test failed" << endl;    
    }

    //유효성 검사
    VehicleStatus receivedStatus{};

    if (!deserializeVehicleStatus(buffer, writtenSize, receivedStatus))
    {
        cerr << "Deserialization failed" << endl;
        return 1;
    }

    ValidationResult result = validateVehicleStatus(receivedStatus);

    if (result != ValidationResult::Success)
    {
        cerr << "Message validation failed" << endl;
        cerr << "Error Code : " << static_cast<int>(result) << " (" << validationResultName(result) << ")" << endl;

        return 1;
    }

    //원본 데이터와 복원 데이터를 비교하는 round trip test
    bool roundTripPassed = compareVehicleStatus(sendStatus, receivedStatus);
    if (roundTripPassed)
    {
        cout << "Round-trip test passed" << endl;
    }
    else
    {
        cout << "Round-trip test failed" << endl;
    }
    
    //최종 판단
    if (!goldenPassed || !roundTripPassed)
    {
        cout << "TEST FAILED" << endl;
        return 1;
    }

    cout << "ALL TESTS PASSED" << endl;

    return 0;
}