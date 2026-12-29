#include <gtest/gtest.h>

#include "protocol/VehicleStatus.h"
#include "protocol/Serializer.h"
#include "protocol/Deserializer.h"
#include "protocol/Validator.h"
#include "vehicle_status_compare.h"

#include <array>
#include <cerrno>
#include <cstddef>
#include <cstdint>
#include <cstring>

#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <sys/time.h>
#include <unistd.h>

using namespace std;

class UdpIntegrationTest : public testing::Test
{
protected:
    int receiverFd = -1;
    int senderFd = -1;
    sockaddr_in receiverAddr{};

    void SetUp() override
    {
        receiverFd = socket(AF_INET, SOCK_DGRAM, 0);
        ASSERT_NE(receiverFd, -1) << strerror(errno);

        receiverAddr.sin_family = AF_INET;
        receiverAddr.sin_port = htons(0);
        receiverAddr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);

        const int bindResult = ::bind(
            receiverFd,
            reinterpret_cast<const sockaddr*>(&receiverAddr),
            sizeof(receiverAddr)
        );
        ASSERT_EQ(bindResult, 0) << strerror(errno);

        socklen_t addrLength = sizeof(receiverAddr);
        const int nameResult = getsockname(
            receiverFd,
            reinterpret_cast<sockaddr*>(&receiverAddr),
            &addrLength
        );
        ASSERT_EQ(nameResult, 0) << strerror(errno);
        ASSERT_NE(ntohs(receiverAddr.sin_port), 0);

        timeval timeout{};
        timeout.tv_sec = 1;
        timeout.tv_usec = 0;

        const int timeoutResult = setsockopt(
            receiverFd, SOL_SOCKET, SO_RCVTIMEO, &timeout, sizeof(timeout)
        );
        ASSERT_EQ(timeoutResult, 0) << strerror(errno);

        senderFd = socket(AF_INET, SOCK_DGRAM, 0);
        ASSERT_NE(senderFd, -1) << strerror(errno);
    }

    void TearDown() override
    {
        if (senderFd >= 0)
        {
            close(senderFd);
            senderFd = -1;
        }

        if (receiverFd >= 0)
        {
            close(receiverFd);
            receiverFd = -1;
        }
    }
};

TEST_F(UdpIntegrationTest, PreservesAllFields)
{
    VehicleStatus sendStatus{};
    sendStatus.vehicleId = 100;
    sendStatus.sessionId = 200;
    sendStatus.sequenceNumber = 300;
    sendStatus.timestamp = 1000000;
    sendStatus.positionX = -1000;
    sendStatus.positionY = 2500;
    sendStatus.velocity = 1234;
    sendStatus.acceleration = -250;
    sendStatus.heading = 9000;

    const auto sendResult = validateVehicleStatus(sendStatus);
    ASSERT_EQ(sendResult, ValidationResult::Success)
        << validationResultName(sendResult);

    array<uint8_t, VEHICLE_STATUS_SIZE> sendBuffer{};
    size_t writtenSize = 0;
    ASSERT_TRUE(serializeVehicleStatus(
        sendStatus, sendBuffer.data(), sendBuffer.size(), writtenSize
    ));
    ASSERT_EQ(writtenSize, VEHICLE_STATUS_SIZE);

    const ssize_t sentSize = sendto(
        senderFd, sendBuffer.data(), writtenSize, 0,
        reinterpret_cast<const sockaddr*>(&receiverAddr), sizeof(receiverAddr)
    );
    ASSERT_NE(sentSize, -1) << "sendto failed: " << strerror(errno);
    ASSERT_EQ(static_cast<size_t>(sentSize), writtenSize);

    array<uint8_t, VEHICLE_STATUS_SIZE> recvBuffer{};

    const ssize_t receivedSize = recvfrom(
        receiverFd, recvBuffer.data(), recvBuffer.size(), MSG_TRUNC,
        nullptr, nullptr
    );
    if (receivedSize == -1)
    {
        const int error = errno;
        if (error == EAGAIN || error == EWOULDBLOCK)
        {
            FAIL() << "UDP receive timeout (1 s)";
        }
        FAIL() << "recvfrom failed: " << strerror(error);
    }

    const auto length = static_cast<size_t>(receivedSize);
    ASSERT_TRUE(validateMessageLength(length)) << "Datagram length: " << length;
    ASSERT_EQ(length, writtenSize);

    VehicleStatus receivedStatus{};
    ASSERT_TRUE(deserializeVehicleStatus(recvBuffer.data(), length, receivedStatus));

    const auto recvResult = validateVehicleStatus(receivedStatus);
    ASSERT_EQ(recvResult, ValidationResult::Success)
        << validationResultName(recvResult);

    EXPECT_TRUE(compareVehicleStatus(sendStatus, receivedStatus))
        << "VehicleStatus mismatch after UDP transfer";
}
