#ifndef __SERVER__
#define __SERVER__

#include <arpa/inet.h>
#include <netinet/in.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>
#include <pthread.h>

int TestServerOpen();

void ServerOpen();

#define PORT 13200
#define MAX_BUFFER ((1 << 16) - 1)
#define MAX_CLIENT ((1 << 8) - 1)

struct _THREAD_DATA_ {
  void *addr1;
  void *addr2;
  void *addr3;
  void *addr4;
  void *addr5;
};

#endif // !__SERVER__