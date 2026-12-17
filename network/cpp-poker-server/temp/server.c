#include "server.h"

void *Client_Handle(void *arg);
int CommandParse(char *pContent, int pLength, struct _THREAD_DATA_ *pData);

void ServerOpen() {
  printf("Server Openning...\n");
  printf("Server IP: %s, PORT: %d \n", "nugunga.com", PORT);

  int client_count = 0;
  int *client_sockets = (int *)malloc(sizeof(int) * MAX_CLIENT);
  
  pthread_mutex_t mutex;
  pthread_mutex_init(&mutex, NULL);
  
  int server_socket = socket(AF_INET, SOCK_STREAM, 0);
  if(server_socket < 0) {
      perror("socket");
      goto ERR;
  }

  struct sockaddr_in server_addres;
  memset(&server_addres, 0, sizeof(server_addres));
  server_addres.sin_family = AF_INET;
  server_addres.sin_addr.s_addr = htonl(INADDR_ANY);
  server_addres.sin_port = htons(13200);

  if(bind(server_socket, (struct sockaddr *)&server_addres, sizeof(server_addres)) < 0) {
      perror("bind");
      goto ERR;
  } 

  printf("Server Listening\n");
  if(listen(server_socket, 5) < 0) {
      perror("listen");
      goto ERR;
  }
  
  pthread_t _thread;
  struct sockaddr_in client_addres;
  while (1)
  {
    socklen_t client_addres_size = sizeof(client_addres);
    int client_socket = accept(server_socket, (struct sockaddr *)&client_addres, &client_addres_size);
    if(client_socket < 0) {
        perror("accept");
        goto ERR;
    }

    pthread_mutex_lock(&mutex);
    client_sockets[client_count++] = client_socket;
    printf("%p\n", client_sockets);
    pthread_mutex_unlock(&mutex);

    struct _THREAD_DATA_ Data = {
      (void *)&client_socket,
      (void *)&client_count,
      (void *)client_sockets,
      (void *)&mutex,
      (void *)&client_addres
    };
    pthread_create(&_thread, NULL, Client_Handle, (void *)&Data);
    pthread_detach(_thread);
    printf("Connected client IP : %s\n", inet_ntoa(client_addres.sin_addr));
  }
  
  close(server_socket);
  return;
ERR:
  fprintf(stderr, "이잉 오류 난닸게");
  return;
}

void *Client_Handle(void *arg) {
  struct _THREAD_DATA_ *param = (struct _THREAD_DATA_ *) arg;
  int *client_socket = (int *)param->addr1;
  int *client_count = (int *)param->addr2;
  int *client_sockets = (int *)param->addr3;
  printf("%p\n", client_sockets);
  pthread_mutex_t *mutex = (pthread_mutex_t *)param->addr4;
  struct sockaddr_in *client_address = (struct sockaddr_in *)param->addr5;

  int str_len = 0;
  char msg[MAX_BUFFER];

  // 클라이언트가 close를 날린다면 EOF가 도달해서 read 함수가 0을 반환한다
  while((str_len = read(*client_socket, msg, sizeof(msg))) != 0)
  {
    printf("[1/%d] Client[%s] : %s\n", *client_count, inet_ntoa(client_address->sin_addr), msg);
    // send(client_sockets[0], msg, str_len, 0);

    pthread_mutex_lock(mutex);
    for (size_t i = 0; i < *client_count; i++)
      printf("Client FD[%zu]: %d\n", i, client_sockets[i]);
    printf("Connect Client FD :%d\n", *client_socket);
    pthread_mutex_unlock(mutex);

    write(*client_socket, msg, str_len);
  }

  // 클라이언트 
  pthread_mutex_lock(mutex);
  for(int i=0; i < *client_count; i++) {
      if(*client_socket == client_sockets[i]) {
          while(++i < *client_count) {
              client_sockets[i-1] = client_sockets[i];
          }
          break;
      }    
  }

  (*client_count)--;
  pthread_mutex_unlock(mutex);
  close(*client_socket);
  return NULL;
ERR:
  fprintf(stderr, "이잉 오류 난닸게");
  return NULL;
}

int CommandParse(char *pContent, int pLength, struct _THREAD_DATA_ *pData) {
  int *client_socket = (int *)pData->addr1;
  int *client_count = (int *)pData->addr2;
  int *client_sockets = (int *)pData->addr3;
  pthread_mutex_t *mutex = (pthread_mutex_t *)pData->addr4;
  struct sockaddr_in *client_address = (struct sockaddr_in *)pData->addr5;

  printf("[1/%d] Client[%s] : %s\n", *client_count, inet_ntoa(client_address->sin_addr), pContent);

  pthread_mutex_lock(mutex);
  for(int i=0; i < *client_count; i++) {
    write(client_sockets[i], pContent, pLength);
  }
  pthread_mutex_unlock(mutex);

  return 0;
}