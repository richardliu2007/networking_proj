#pragma once
#include <unistd.h>

// copying disabled
class Socket
{
    private:
        int desc {-1};
    public:
        Socket(int a)
        {
            desc = a;
        }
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
        // disable copying
        Socket(const Socket&) = delete;
        Socket& operator=(const Socket&) = delete;
};