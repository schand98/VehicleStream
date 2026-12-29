#include <iostream>
#include <cstdio>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#include "protocol/VehicleStatus.h"
#include "protocol/Validator.h"
#include "protocol/Deserializer.h"

#include <array>
#include <cstdint>
#include <cstddef>

using namespace std;

int main()
{
    //UDP 소켓 생성
    int sockFd = socket(AF_INET, SOCK_DGRAM, 0);

    if (sockFd == -1)
    {
        perror("socket");
        return 1;
    }

    cout << "Socket created successfully" << endl;
    cout << "Socket FD: " << sockFd << endl;

    //수신 주소 정보 설정
    sockaddr_in receiverAddr{}; //멤버 변수들을 모두 0으로 초기화

    receiverAddr.sin_family = AF_INET;
    receiverAddr.sin_port = htons(50000);
    receiverAddr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);

    //바인드 과정
    if (bind(sockFd, reinterpret_cast<const sockaddr*>(&receiverAddr), sizeof(receiverAddr)) == -1)
    {
        perror("bind");
        close(sockFd);
        return 1;
    }

    cout << "Bind successful" << endl;
    cout << "Listening on 127.0.0.1:50000" << endl;

    //수신 버퍼 생성
    array<uint8_t, VEHICLE_STATUS_SIZE> buffer{};

    //UDP 메시지 수신
    const ssize_t receivedSize = recvfrom(
        sockFd,
        buffer.data(),
        buffer.size(),
        MSG_TRUNC,
        nullptr,
        nullptr
    );

    //수신 오류 검사
    if (receivedSize == -1)
    {
        perror("recvfrom");
        close(sockFd);
        return 1;
    }

    //수신 길이 자료형 변환
    const auto length = static_cast<size_t>(receivedSize);

    cout << "Datagram length: " << length << " bytes" << endl;

    if (!validateMessageLength(length))
    {
        cerr << "Invalid message length" << endl;
        close(sockFd);
        return 1;
    }

    cout << "Valid message length" << endl;

    close(sockFd);

    //차량 상태 데이터 저장 구조체
    VehicleStatus status{};

    //역직렬화
    if (!deserializeVehicleStatus(buffer.data(), length, status))
    {
        cerr << "Deserialization failed" << endl;

        return 1;
    }

    const auto result = validateVehicleStatus(status);

    if (result != ValidationResult::Success)
    {
        cerr << "Invalid incoming status: "
             << validationResultName(result) << endl;

        return 1;
    }

    cout << "Valid vehicle status" << endl;

    // 복원된 차량 상태 출력
    cout << "Vehicle ID: "
         << status.vehicleId << endl;

    cout << "Session ID: "
         << status.sessionId << endl;

    cout << "Sequence Number: "
         << status.sequenceNumber << endl;

    cout << "Timestamp: "
         << status.timestamp << endl;

    cout << "Position X: "
         << status.positionX << endl;

    cout << "Position Y: "
         << status.positionY << endl;

    cout << "Velocity: "
         << status.velocity << endl;

    cout << "Acceleration: "
         << status.acceleration << endl;

    cout << "Heading: "
         << status.heading << endl;

    
    return 0;
}