#include <sys/types.h>
#include <stdio.h>
#include <unistd.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <string.h>
#include "ioutils.h"

ssize_t read_all(int fd, void *buf, size_t *len)
{
  size_t nleft;  /* number of bytes left in buffer */
  ssize_t nread; /* num of bytes by one read() operation */
  ssize_t total; /* total number of bytes by all read() operations */
  char *ptr;     /* buffer pointer */

  ptr   = buf;
  nleft = *len;
  total = 0;

  while (nleft > 0) {
    if ((nread = read(fd, ptr, *len)) < 0) {
      perror("read_all");
      break;
    }
    if (nread == 0) { /* EOF */
      break;
    }
    /* shrink buffer */
    nleft -= nread;
    ptr   += nread;
    *len   = nleft;

    total += nread;
  }

  *len = total;

  return ((nread == -1) ? -1 : 0);
}

ssize_t write_all(int fd, void *buf, size_t *len)
{
  size_t nleft;    /* number of bytes left in buffer */
  ssize_t nwrite;  /* num of bytes by one write() operation */
  ssize_t total;   /* total number of bytes by all write() operations */
  const char *ptr; /* buffer pointer */

  ptr   = buf;
  nleft = *len;
  total = 0;

  while (nleft > 0) {
    if ((nwrite = write(fd, ptr, *len)) == -1) {
      perror("write_all");
      break;
    }
    /* shrink buffer */
    nleft -= nwrite;
    ptr   += nwrite;
    *len   = nleft;

    total += nwrite;
  }

  *len = total;

  return ((nwrite == -1) ? -1 : 0);
}

int read_path_name(int sock_fd, char *buf, int len)
{
  char line[MAX_LEN];
  ssize_t nread = 0;
  int total_len = 0;
  char *ptr;
  int can_read;

  if (len > MAX_LEN)
    len = MAX_LEN;
  can_read = 1;
  strcpy(buf, "\0");

  while (can_read) {
    /* read the path name of the file to be sent */
    if ((nread = read(sock_fd, line, len)) < 0) {
      perror("read");
      return -1;
    }

    total_len += nread;
    if (total_len > len) { /* path name overflow */
      printf("[Error] Receive path name error!\n");
      return -1;
    }

    if ((ptr = strstr(line, "\r\n")) == NULL) {
      if (total_len <= len)
        strcat(buf, line);
    } else {
      strncat(buf, line, ptr-line);
      can_read = 0;
    }

    fprintf(stderr, "[Info] Client requests file: %s\n", buf);
  }

  return 0;
}

int send_file(int sock_fd, char *path_name)
{
  int file_fd, file_size, read_left, status;
  size_t read_len, len;
  struct stat file_stat;
  char buffer[MAX_LEN];

  /* open file */
  if ((file_fd = open(path_name, O_RDONLY)) < 0) {
    perror("open");
    goto fail;
  }

  /* get the size of file */
  if (fstat(file_fd, &file_stat) < 0) {
    perror("fstat");
    goto fail;
  }
  file_size = file_stat.st_size;

  read_left = file_size;
  len = MAX_LEN;

  while (read_left > 0) {
    /* read from file */
    read_len = MAX_LEN;
    if ((status = read_all(file_fd, buffer, &read_len)) < 0) {
      fprintf(stderr, "[Error] Read from file error!\n");
      goto fail;
    }
    read_left -= read_len;

    /* write to client over the network */
    len = read_len;
    if ((status = write_all(sock_fd, buffer, &len)) < 0) {
      fprintf(stderr, "[Error] Write to client error!\n");
      goto fail;
    }

    if (read_len == 0 && read_left != 0) {
      fprintf(stderr, "[Error] The file is not read fully!\n");
      goto fail;
    }

    if (read_left == 0) {
      fprintf(stderr, "[Info] File sent.\n");
    }
  }

  close(file_fd);

  return 0;

fail:
  if (file_fd >= 0) {
    close(file_fd);
  }
  return -1;
}

/* vim:set ts=2 sts=2 sw=2: */
/* vim:set fdm=marker fdl=32 fmr={,} fdc=3: */
