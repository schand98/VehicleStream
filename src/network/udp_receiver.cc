#include <iostream>
#include <cstdio>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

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

    //바인딩 상태 확인하기 위해 임시코드
    cout << "Press Enter to exit..." << endl;

    cin.get();

    close(sockFd);

    return 0;
}