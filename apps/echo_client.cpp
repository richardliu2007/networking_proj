#include <sys/socket.h>
#include <iostream>
#include <unistd.h>
#include <netinet/in.h>
#include <errno.h>
#include <arpa/inet.h>
#include <algorithm>
#include <cstring>
#include <random>
#include "../include/socket.h"


void generateData(char* buffer, size_t size)
{
    std::mt19937 gen {42};
    std::uniform_int_distribution<int> dist {0, 255};

    for (size_t i = 0; i < size; ++i)
    {
        buffer[i] = static_cast<char>(dist(gen));
    }
}

// request a connection to the server, then send data
int main()
{
    sockaddr_in addr {};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(8080);
    inet_pton(AF_INET, "127.0.0.1", &addr.sin_addr.s_addr);

    char data[20000];
    generateData(data, sizeof(data));

    char buffer[4096];

    Socket client {socket(AF_INET, SOCK_STREAM, 0)};
    if (client.get() == -1)
    {
        int err {errno};
        std::cerr << "error allocating socket, returning. errno value: " << err;
        return 1;
    }

    int res {connect(client.get(), reinterpret_cast<const sockaddr*>(&addr), sizeof(addr))};
    if (res == -1)
    {
        // if (errno != EINTR and errno != EINPROGRESS)
        // {
        int err {errno};
        std::cerr << "error connecting to server, returning. errno value: " << err;
        return 1;
        // }
    }

    size_t chunkSize {4096*sizeof(char)};
    //start of chunk being sent
    char* sent {data};
    //data up to this point has been echoed
    char* end {data + sizeof(data)};
    while (sent < end)
    {
        ssize_t m {send(client.get(), sent, std::min(chunkSize, static_cast<size_t>(end - sent)), MSG_NOSIGNAL)};
        if (m == -1)
        {
            if (errno == EINTR)
            {
                continue;
            }
            else
            {
                int err {errno};
                std::cerr << "error sending data, returning. errno value: " << err;
                return 1;
            }
        }
        else if (m == 0)
        {
            std::cerr << "send failed to make progress, returning";
            return 1;
        }
        sent = sent + m;
        ssize_t toConfirm {m};
        while (toConfirm > 0)
        {
            ssize_t received {recv(client.get(), buffer, toConfirm, 0)};
            if (received == -1)
            {
                if (errno != EINTR)
                {
                    // terminate connection
                    int err {errno};
                    std::cerr << "faulty connection, returning. errno value: " << err;
                    return 1;
                }
                continue;
            }
            else if (received == 0)
            {
                std::cerr << "premature server-side termination, returning";
                return 1;
            }
            if (std::memcmp(sent - toConfirm, buffer, received) != 0)
            {
                std::cerr << "data mismatch, returning";
                return 1;
            }
            toConfirm = toConfirm - received;
        }
    }
    std::cout << "Successfully sent payload and received echo\n";
    return 0;
}