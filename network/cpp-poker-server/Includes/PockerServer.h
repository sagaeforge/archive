#ifndef __POCKER_SERVER_H__
#define __POCKER_SERVER_H__

#include <arpa/inet.h>
#include <netinet/in.h>
#include <stdint.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>
#include <pthread.h>

#include "ServerString.h"

#define PORT 13200
#define MAX_BUFFER (sizeof(wchar_t) * (1 << 10))
#define MAX_CLIENT (1 << 7)

typedef struct
{
  int* m_ClientCount;
  int* m_ServerSocket;
  int* m_ClientSocket;
  int* m_ClientSockets;
  socklen_t* m_ClientAddressSize;
  struct sockaddr_in *m_ClientAddres;
} ThreadSharedData_t;

void Server         ();
bool Server_Init    (int *pServerSocket, struct sockaddr_in *pServerAddress);
bool Server_Bind    (int *pServerSocket, struct sockaddr_in *pServerAddress);
bool Server_Listen  (int *pServerSocket);
bool Server_Main    (int *pServerSocket);
bool Server_Commnad (ThreadSharedData_t *pSharedData, string_t* pMsg);

bool      Server_Send    (ThreadSharedData_t *pSharedData, string_t* pMsg);
bool      Server_SendAt  (ThreadSharedData_t *pSharedData, string_t* pMsg, int targetClientID);
string_t* Server_Read    (ThreadSharedData_t *pSharedData);
string_t* Server_ReadAt  (ThreadSharedData_t *pSharedData, int targetClientID);

void *Client_Handle(void *pParam);
string_t* Client_GetIP(struct sockaddr_in *ClientAddress);


#endif // !__POCKER_SERVER_H__