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

using namespace std;

int main()
{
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

    //송신 데이터 크기 설정과
    constexpr size_t kSendSize = VEHICLE_STATUS_SIZE;

    //송신 버퍼 생성
    array<uint8_t, kSendSize> buffer{};

    //UDP 데이터 송신
    const ssize_t sentSize = sendto(
        sockFd,
        buffer.data(),
        buffer.size(),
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
    if (static_cast<size_t>(sentSize) != buffer.size())
    {
        cerr << "Unexpected send length" << endl;

        close(sockFd);

        return 1;
    }

    cout << "Sent " << sentSize << " bytes" << endl;

    close(sockFd);

    return 0;
}