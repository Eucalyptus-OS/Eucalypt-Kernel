#pragma once

#include <stdint.h>

#define AF_UNIX 1
#define SOCK_STREAM 1

typedef uint16_t eucalypt_sa_family_t;

struct eucalypt_sockaddr {
    eucalypt_sa_family_t sa_family;
    char sa_data[14];
};

struct eucalypt_sockaddr_un {
    eucalypt_sa_family_t sun_family;
    char sun_path[108];
};
