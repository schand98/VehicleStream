#include "protocol/VehicleStatus.h"

#include <iostream>
#include <cstdio>
#include <array>
#include <cstdint>
#include <cstddef>

#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#include "protocol/Serializer.h"
#include "protocol/Validator.h"

using namespace std;

int main()
{

    VehicleStatus status{};

    status.vehicleId = 100;
    status.sessionId = 200;
    status.sequenceNumber = 300;

    status.timestamp = 1000000;

    status.positionX = -1000;
    status.positionY = 2500;

    status.velocity = 1234;
    status.acceleration = -250;
    status.heading = 9000;

    //송신 데이터 유효성 검사
    const auto result = validateVehicleStatus(status);

    if (result != ValidationResult::Success)
    {
        cerr << "Invalid outgoing status: "
             << validationResultName(result) << endl;

        return 1;
    }

    //송신 버퍼 생성
    array<uint8_t, VEHICLE_STATUS_SIZE> buffer{};

    size_t writtenSize = 0;

    //차량 상태 직렬화
    if (!serializeVehicleStatus(
            status,
            buffer.data(),
            buffer.size(),
            writtenSize))
    {
        cerr << "Serialization failed" << endl;

        return 1;
    }

    //UDP 송신 소켓 생성
    const int sockFd = socket(AF_INET, SOCK_DGRAM, 0);

    if (sockFd == -1)
    {
        perror("socket");
        return 1;
    }

    cout << "Socket created successfully" << endl;
    cout << "Socket FD: " << sockFd << endl;

    //목적지 주소 설정
    sockaddr_in destAddr{};

    destAddr.sin_family = AF_INET;
    destAddr.sin_port = htons(50000);
    destAddr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);


    //UDP 데이터 송신
    const ssize_t sentSize = sendto(
        sockFd,
        buffer.data(),
        writtenSize,
        0,
        reinterpret_cast<const sockaddr*>(&destAddr),
        sizeof(destAddr)
    );

    //송신 오류 검사
    if(sentSize == -1)
    {
        perror("sendto");

        close(sockFd);

        return 1;
    }

    //송신 길이 검사
    if (static_cast<size_t>(sentSize) != writtenSize)
    {
        cerr << "Unexpected send length" << endl;

        close(sockFd);

        return 1;
    }

    cout << "Sent " << sentSize << " bytes" << endl;

    close(sockFd);

    return 0;
}