//io_test.cpp
#include <gtest/gtest.h>
#include <sys/socket.h>
#include <iostream>
#include <unistd.h>
#include <netinet/in.h>
#include <errno.h>
#include <fcntl.h>
#include "../include/socket.h"
#include "../include/io.h"
#include <optional>
#include <utility>
#include <type_traits>
#include <vector>
#include <algorithm>
#include <iterator>
#include "../include/algorithms.h"

TEST(SendAllTest, TestPartialWritesExact)
{
    size_t limit {5};
    char buffer[1000];
    generateData(buffer, sizeof(buffer));

    int fd {5};
    ASSERT_GE(fd, 0);
    std::vector<char> fake_send_res{};
    
    //just append values to fake_send_res
    auto fake_send = [limit, &fake_send_res](int fd, const char* buffer, size_t len, int flag)
    {
        for (size_t i = 0; i < std::min(len, limit); ++i)
        {
            fake_send_res.push_back(buffer[i]);
        }
        return std::min(len, limit);
    };

    ASSERT_TRUE(send_all(fake_send, fd, buffer, 1000));
    ASSERT_TRUE(std::equal(std::begin(buffer), std::end(buffer),
                       fake_send_res.begin(), fake_send_res.end()));  // true)

}

TEST(SendAllTest, TestPartialWritesInexact)
{
    size_t limit {6};
    char buffer[1000];
    generateData(buffer, sizeof(buffer));

    int fd {5};
    ASSERT_GE(fd, 0);
    std::vector<char> fake_send_res{};
    
    //just append values to fake_send_res
    auto fake_send = [limit, &fake_send_res](int fd, const char* buffer, size_t len, int flag)
    {
        for (size_t i = 0; i < std::min(len, limit); ++i)
        {
            fake_send_res.push_back(buffer[i]);
        }
        return std::min(len, limit);
    };

    ASSERT_TRUE(send_all(fake_send, fd, buffer, 1000));
    ASSERT_TRUE(std::equal(std::begin(buffer), std::end(buffer),
                       fake_send_res.begin(), fake_send_res.end()));  // true)
}

TEST(SendAllTest, TestErrnoEINTR)
{
    size_t limit {6};
    char buffer[1000];
    size_t count {1};
    generateData(buffer, sizeof(buffer));

    int fd {5};
    ASSERT_GE(fd, 0);
    std::vector<char> fake_send_res{};
    
    //just append values to fake_send_res
    auto fake_send = [&count, limit, &fake_send_res](int fd, const char* buffer, size_t len, int flag)
    {
        count++;
        if (count % 4 == 0)
        {
            errno = EINTR;
            return ssize_t(-1);
        }
        for (size_t i = 0; i < std::min(len, limit); ++i)
        {
            fake_send_res.push_back(buffer[i]);
        }
        return ssize_t(std::min(len, limit));
    };

    ASSERT_TRUE(send_all(fake_send, fd, buffer, 1000));
    ASSERT_TRUE(std::equal(std::begin(buffer), std::end(buffer),
                       fake_send_res.begin(), fake_send_res.end()));  // true)
}

TEST(SendAllTest, TestErrnoOther)
{
    size_t limit {6};
    char buffer[1000];
    size_t count {1};
    generateData(buffer, sizeof(buffer));

    int fd {5};
    ASSERT_GE(fd, 0);
    std::vector<char> fake_send_res{};
    
    //just append values to fake_send_res
    auto fake_send = [&count, limit, &fake_send_res](int fd, const char* buffer, size_t len, int flag)
    {
        count++;
        if (count % 4 == 0)
        {
            errno = EIO;
            return ssize_t(-1);
        }
        for (size_t i = 0; i < std::min(len, limit); ++i)
        {
            fake_send_res.push_back(buffer[i]);
        }
        return ssize_t(std::min(len, limit));
    };

    ASSERT_FALSE(send_all(fake_send, fd, buffer, 1000));
    constexpr std::size_t prefix_len = 12;
    ASSERT_LE(prefix_len, std::size(buffer));
    EXPECT_TRUE(std::equal(fake_send_res.begin(), fake_send_res.end(),
                        std::begin(buffer), std::begin(buffer) + prefix_len));
}

TEST(SendAllTest, TestSendZero)
{
    size_t limit {6};
    char buffer[1000];
    size_t count {1};
    generateData(buffer, sizeof(buffer));

    int fd {5};
    ASSERT_GE(fd, 0);
    std::vector<char> fake_send_res{};
    
    //just append values to fake_send_res
    auto fake_send = [&count, limit, &fake_send_res](int fd, const char* buffer, size_t len, int flag)
    {
        count++;
        if (count % 4 == 0)
        {
            return ssize_t(0);
        }
        for (size_t i = 0; i < std::min(len, limit); ++i)
        {
            fake_send_res.push_back(buffer[i]);
        }
        return ssize_t(std::min(len, limit));
    };

    ASSERT_FALSE(send_all(fake_send, fd, buffer, 1000));
    constexpr std::size_t prefix_len = 12;
    ASSERT_LE(prefix_len, std::size(buffer));
    EXPECT_TRUE(std::equal(fake_send_res.begin(), fake_send_res.end(),
                        std::begin(buffer), std::begin(buffer) + prefix_len));
}