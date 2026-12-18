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