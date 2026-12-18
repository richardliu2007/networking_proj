//socket_test.cpp
#include <gtest/gtest.h>
#include <sys/socket.h>
#include <iostream>
#include <unistd.h>
#include <netinet/in.h>
#include <errno.h>
#include <fcntl.h>
#include "../include/socket.h"
#include <optional>
#include <utility>
#include <type_traits>


static_assert(!std::is_copy_constructible_v<Socket>);
static_assert(!std::is_copy_assignable_v<Socket>);

static_assert(std::is_move_constructible_v<Socket>);


TEST(SocketTest, ConstructionPreservesDescriptor)
{
    int fd {socket(AF_INET, SOCK_STREAM, 0)};
    ASSERT_GE(fd, 0);
    Socket a {fd};
    EXPECT_EQ(a.get(), fd);
    EXPECT_GE(fcntl(fd, F_GETFD), 0);
}

TEST(SocketTest, DestructionClosesDescriptor)
{
    std::optional<Socket> a;
    int fd {socket(AF_INET, SOCK_STREAM, 0)};
    ASSERT_GE(fd, 0);
    a.emplace(fd);
    EXPECT_EQ(a->get(), fd);
    a.reset();
    int result {fcntl(fd, F_GETFD)};
    int err {errno};
    EXPECT_EQ(result, -1);
    EXPECT_EQ(err, EBADF);
}

TEST(SocketTest, InvalidDescriptorIsSafe)
{
    EXPECT_NO_THROW(Socket a {-1});
}

TEST(SocketTest, MoveTransfersOwnership)
{
    std::optional<Socket> a;
    std::optional<Socket> b;
    int fd {socket(AF_INET, SOCK_STREAM, 0)};
    ASSERT_GE(fd, 0);

    a.emplace(fd);
    EXPECT_NE(fd, -1);
    EXPECT_EQ(a->get(), fd);
    b.emplace(std::move(*a));
    EXPECT_EQ(a->get(), -1);
    EXPECT_EQ(b->get(), fd);
    EXPECT_NE(fcntl(fd, F_GETFD), -1);
    a.reset();
    EXPECT_NE(fcntl(fd, F_GETFD), -1);
    b.reset();
    EXPECT_EQ(fcntl(fd, F_GETFD), -1);
}