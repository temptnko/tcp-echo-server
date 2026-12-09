#include <arpa/inet.h>
#include <asm-generic/socket.h>
#include <netinet/in.h>
#include <stdio.h>
#include <sys/socket.h>
#include <unistd.h>

#include "../include/options.h"

#define READY 0
#define DEFAULT_PORT 7788

int service(options_t *options) {
  int opt = 1;
  int fd = socket(AF_INET, SOCK_STREAM, 0);
  if (fd == -1) {
    perror("socket");
    return 1;
  }
  if (setsockopt(fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) != 0) {
    close(fd);
    perror("setsockopt");
    return 1;
  }
  struct sockaddr_in sockaddrin = {0};
  if (READY == 0) {
    sockaddrin.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
  } else {
    sockaddrin.sin_addr.s_addr = htonl(INADDR_ANY);
  }
  sockaddrin.sin_family = AF_INET;
  sockaddrin.sin_port = DEFAULT_PORT;
  if (bind(fd, (struct sockaddr *)&sockaddrin, sizeof(sockaddrin)) != 0) {
    close(fd);
    perror("bind");
    return 1;
  }
  if (listen(fd, 1) != 0) {
    close(fd);
    perror("listen");
    return 1;
  }
  while (1) {
  }

  return 0;
}
