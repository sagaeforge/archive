
#include "PockerServer.h"

void Server()
{
  printf("Server Openning...\n");
  printf("Server IP: %s, PORT: %d \n", "nugunga.com", PORT);

  int server_socket;
  struct sockaddr_in server_addres;
  if (!Server_Init(&server_socket, &server_addres))
    return;

  if (!Server_Bind(&server_socket, &server_addres))
    return;

  if (!Server_Listen(&server_socket))
    return;

  Server_Main(&server_socket);
}

bool Server_Init(int *pServerSocket, struct sockaddr_in *pServerAddress)
{
  int _a = socket(AF_INET, SOCK_STREAM, 0);
  if (_a < 0)
  {
    perror("socket");
    return false;
  }
  *pServerSocket = _a;

  memset(pServerAddress, 0, sizeof(*pServerAddress));
  pServerAddress->sin_family = AF_INET;
  pServerAddress->sin_addr.s_addr = htonl(INADDR_ANY);
  pServerAddress->sin_port = htons(13200);

  return true;
}

bool Server_Bind(int *pServerSocket, struct sockaddr_in *pServerAddress)
{
  if (bind(*pServerSocket, (struct sockaddr *)pServerAddress, sizeof(*pServerAddress)) < 0)
  {
    perror("bind");
    return false;
  }

  return true;
}

bool Server_Listen(int *pServerSocket)
{
  if (listen(*pServerSocket, 5) < 0)
  {
    perror("listen");
    return false;
  }
  return true;
}

pthread_mutex_t *gr_mutex;

bool Server_Main(int *pServerSocket)
{

  pthread_t _thread;
  pthread_mutex_t mutex;
  pthread_mutex_init(&mutex, NULL);
  gr_mutex = &mutex;

  int client_count = 0;
  int *client_sockets = (int *)malloc(sizeof(int) * MAX_CLIENT);

  while (true)
  {
    struct sockaddr_in client_addres;
    socklen_t client_addres_size = sizeof(client_addres);
    int client_socket = accept(*pServerSocket, (struct sockaddr *)&client_addres, &client_addres_size);
    if (client_socket < 0)
    {
      perror("accept");
      return false;
    }

    ThreadSharedData_t sharedData;
    sharedData.m_ClientCount = &client_count;
    sharedData.m_ServerSocket = pServerSocket;
    sharedData.m_ClientSocket = &client_socket;
    sharedData.m_ClientSockets = client_sockets;
    sharedData.m_ClientAddressSize = &client_addres_size;
    sharedData.m_ClientAddres = &client_addres;

    char tempBuf[2];
    if (MAX_CLIENT <= client_count + 1)
    {
      tempBuf[0] = 1;
      tempBuf[1] = 1;
      write(client_socket, tempBuf, 2);
      continue;
    }
    tempBuf[0] = 0;
    tempBuf[1] = 0;
    write(client_socket, tempBuf, 2);

    pthread_mutex_lock(&mutex);
    client_sockets[client_count++] = client_socket;
    pthread_mutex_unlock(&mutex);

    pthread_create(&_thread, NULL, Client_Handle, &sharedData);
    pthread_detach(_thread);
    Console_Printf(_STR_("Connected client IP : %s\n"), Client_GetIP(&client_addres));
  }

  close(*pServerSocket);
}

void *Client_Handle(void *pParam)
{
  ThreadSharedData_t *sharedData = (ThreadSharedData_t *)pParam;

  int str_len = 0;
  char msg[MAX_BUFFER];

  do
  {
    str_len = read(*sharedData->m_ClientSocket, msg, sizeof(msg));
    if (str_len == 0)
      break;

    printf("Log::Cliend[id:%d] read : %s\n", *sharedData->m_ClientSocket, msg);
    Server_Commnad(sharedData, _STR_(msg));

  } while (true);

  return NULL;
}

string_t *Client_GetIP(struct sockaddr_in *ClientAddress)
{
  return _STR_(inet_ntoa(ClientAddress->sin_addr));
}

bool Server_Commnad(ThreadSharedData_t *pSharedData, string_t *pMsg)
{
  size_t i;
  for (i = 0; i < *pSharedData->m_ClientCount; i++)
  {
    int d;
    chs_t msg = String_UTF8Decoder(pMsg->m_Values, &d);
    write(pSharedData->m_ClientSockets[i], msg, d);
    printf("Log::Cliend[id:%zu] read : %s\n", i, msg);
  }

  return true;
}