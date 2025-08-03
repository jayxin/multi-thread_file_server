#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <pthread.h>
#include <unistd.h>
#include "ioutils.h"

#define BACKLOG 10

/* function of worker thread */
void *handle_request(void *arg)
{
  int conn_fd = *((int*)arg);
  char path_name[MAX_LEN];

  pthread_detach(pthread_self());

  if (read_path_name(conn_fd, path_name, sizeof(path_name)) == -1) {
    fprintf(stderr, "[Error] Read path name error!\n");
  } else {
    if (send_file(conn_fd, path_name) == -1) {
      fprintf(stderr, "[Error] Send file error\n");
    }
  }
  free(arg);
  close(conn_fd);
  pthread_exit(NULL);
}

int main(int argc, char *argv[])
{
  int sock_fd, *conn_fd;
  struct sockaddr_in client_addr, server_addr, tmp_addr;
  socklen_t client_len, tmp_len;

  /* create listening socket */
  if ((sock_fd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
    perror("socket");
    exit(EXIT_FAILURE);
  }

  /* bind listening address for socket */
  bzero(&server_addr, sizeof(server_addr));
  server_addr.sin_family      = AF_INET;
  server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
  server_addr.sin_port        = 0; /* randomly assigned port number */
  if (bind(sock_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("bind");
    exit(EXIT_FAILURE);
  }

  /* find the binded address for listening socket */
  tmp_len = sizeof(struct sockaddr);
  if (getsockname(sock_fd, (struct sockaddr *)&tmp_addr, &tmp_len) < 0) {
    perror("getsockname");
    exit(EXIT_FAILURE);
  }

  /* start listening */
  fprintf(stderr, "[Info] Server is listening on port %d\n", ntohs(tmp_addr.sin_port));
  if (listen(sock_fd, BACKLOG) == -1) {
    perror("listen");
    exit(EXIT_FAILURE);
  }

  /* event loop */
  for (;;) {
    pthread_t tid;

    /* accept connections from client */
    client_len = sizeof(client_addr);
    conn_fd = (int *)malloc(sizeof(int));
    *conn_fd = accept(sock_fd, (struct sockaddr *)&client_addr, &client_len);
    if (*conn_fd < 0) {
      perror("accept");
      continue;
    }

    /* use worker thread to server the request from client */
    if (pthread_create(&tid, NULL, handle_request, conn_fd) != 0) {
      perror("pthread_create");
      break;
    }
  }

  return EXIT_SUCCESS;
}

/* vim:set ts=2 sts=2 sw=2: */
/* vim:set fdm=marker fdl=32 fmr={,} fdc=3: */
