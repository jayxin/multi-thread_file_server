#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/stat.h>
#include <unistd.h>
#include <fcntl.h>
#include "ioutils.h"

#define DOT_PERIOD 50

int main(int argc, char *argv[])
{
  int sock_fd, conn_fd;
  struct sockaddr_in server_addr;
  char cmd_buf[MAX_LEN];
  char recvbuf[MAX_LEN];
  int status;
  size_t len = MAX_LEN;
  int file_fd;
  int dot_number;
  int total_len = 0;
  if (argc != 5) {
    printf("Usage: client <address> <port> <src file> <dst file>\n");
    exit(EXIT_FAILURE);
  }
  if ((sock_fd = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
    perror("sock");
    exit(EXIT_FAILURE);
  }
  bzero(&server_addr, sizeof(server_addr));
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(atoi(argv[2]));
  inet_pton(AF_INET, argv[1], &server_addr.sin_addr);

  conn_fd = connect(sock_fd, (struct sockaddr *)&server_addr, sizeof(server_addr));
  if (conn_fd == -1) {
    perror("connect");
  }

  /* create and write */
  file_fd = open(argv[4], O_CREAT | O_WRONLY);
  if (file_fd == -1) {
    perror("open");
    exit(EXIT_FAILURE);
  }

  len = strlen(argv[3]) + 3;
  snprintf(cmd_buf, len, "%s\r\n", argv[3]);
  if ((status = write_all(sock_fd, cmd_buf, &len)) == -1 ) {
    exit(EXIT_FAILURE);
  }
  len = MAX_LEN;
  printf("\nfile is transferring:\n");
  while ((status = read_all(sock_fd, recvbuf, &len)) == 0) {
    if (len == 0) {
      printf("\nClient has received file!\n");
      break;
    }

    printf(".");
    printf("read length is %d\n", len);
    dot_number++;
    if ((dot_number % DOT_PERIOD) == 0) {
      printf("\n");
      dot_number = 0;
    }
    total_len += len;
    if (write_all(file_fd, recvbuf, &len) == -1) {
      printf("\nClient has some error when receive the file!\n");
      break;
    }
    len = MAX_LEN;
  }
  printf("\nReceived %d bytes\n", total_len);
  close(file_fd);
  close(sock_fd);

  return EXIT_SUCCESS;
}

/* vim:set ts=2 sts=2 sw=2: */
/* vim:set fdm=marker fdl=32 fmr={,} fdc=3: */
