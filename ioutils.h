#ifndef __IOUTILS_H
#define __IOUTILS_H

#define MAX_LEN 1024*10

ssize_t read_all(int fd, void *buf, size_t *len);
ssize_t write_all(int fd, void *buf, size_t *len);
int read_path_name(int sock_fd, char *buf, int len);
int send_file(int sock_fd, char *file_name);

#endif
/* vim:set ts=2 sts=2 sw=2: */
/* vim:set fdm=marker fdl=32 fmr={,} fdc=3: */
