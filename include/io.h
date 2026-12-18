//io.h
#pragma once
#include <sys/socket.h>
#include <cstddef>
#include <cerrno>
#include <unistd.h>

template <typename F>
bool send_all(F&& func, int fd, const char* buffer, size_t n)
{
    bool goodSend {true};
    size_t remaining {n};
    if (n == 0)
    {
        return true;
    }
    while (true)
    {
        ssize_t m = func(fd, &buffer[n-remaining], remaining, MSG_NOSIGNAL);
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
                goodSend = false;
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
            goodSend = false;
            break;
        }
        else
        {
            remaining = remaining - m;
            continue;
        }
    }
    return goodSend;
}
