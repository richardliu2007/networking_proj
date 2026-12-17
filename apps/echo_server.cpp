#include <sys/socket.h>
#include <iostream>
#include <unistd.h>
#include <netinet/in.h>
#include <errno.h>
#include "../include/socket.h"

// sequentially pull a connection request from the accept queue, indefinitely
int main()
{
    sockaddr_in addr {};
    // IPv4
    addr.sin_family = AF_INET;
    addr.sin_port = htons(8080);
    addr.sin_addr.s_addr = htonl(INADDR_ANY);

    // allocate a socket descriptor
    Socket listenSock {socket(AF_INET, SOCK_STREAM, 0)};
    if (listenSock.get() == -1)
    {
        int err {errno};
        std::cerr << "error allocating socket, returning. errno value: " << err;
        return 1;
    }

    // bind socket descriptor to OS port
    if (bind(
        listenSock.get(),
        reinterpret_cast<const sockaddr*>(&addr),
        sizeof(addr)
    ) != 0)
    {
        int err {errno};
        std::cerr << "error binding socket descriptor to local port, returning. errno value: " << err;
        return 1;
    }

    // modify socket to be a listening socket
    if (listen(listenSock.get(), 10) != 0)
    {
        int err {errno};
        std::cerr << "error converting to listening socket, returning. errno value: " << err;
        return 1;
    }

    while (true)
    {
        // b is the connected socket
        Socket connectedSock {accept(listenSock.get(), nullptr, nullptr)};
        if (connectedSock.get() == -1)
        {
            if (errno != EINTR and errno != ECONNABORTED)
            {
                int err {errno};
                std::cerr << "error accepting client connection, returning. errno value: " << err;
                return 1;
            }
            else
            {
                continue;
            }
        }

        // receiver buffer 4kb
        char buffer[4096];

        // receive data from client
        while (true)
        {
            // bytes received by server
            ssize_t n = recv(connectedSock.get(), buffer, sizeof(buffer), 0);

            // client has closed its sending direction
            if (n == 0)
            {
                break;
            }
            // data received
            else if (n > 0)
            {
                int goodSend {};
                ssize_t remaining {n};
                while (true)
                {
                    ssize_t m = send(connectedSock.get(), &buffer[n-remaining], remaining, MSG_NOSIGNAL);
                    if (m == -1)
                    {
                        // signal interrupt, retry send
                        if (errno == EINTR)
                        {
                            continue;
                        }
                        // close connection, indicate bad send
                        else
                        {
                            goodSend = -1;
                            break;
                        }
                    }
                    // successfully pushed bytes back to kernel
                    else if (m == remaining)
                    {
                        break;
                    }
                    // sent 0 bytes; close connection
                    else if (m == 0)
                    {
                        goodSend = -1;
                        break;
                    }
                    else
                    {
                        remaining = remaining - m;
                        continue;
                    }
                }
                if (goodSend == -1)
                {
                    break;
                }
            }
            else
            {
                // signal interrupt
                if (errno == EINTR)
                {
                    continue;
                }
                // other errors, such as connection reset
                else
                {
                    break;
                }
            }
        }
    }
    return 0;
}