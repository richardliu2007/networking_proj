#pragma once
#include <unistd.h>
#include <utility>

// copying disabled
class Socket
{
    private:
        int desc {-1};
    public:
        explicit Socket(int a) : desc(a) {}

        // return socket descriptor value
        int get() const
        {
            return desc;
        }
        ~Socket()
        {
            if (desc >= 0)
            {
                close(desc);
            }
        }
        Socket(Socket&& other) noexcept
        : desc(std::exchange(other.desc, -1)) 
        {}
        // disable copying
        Socket(const Socket&) = delete;
        Socket& operator=(const Socket&) = delete;
};