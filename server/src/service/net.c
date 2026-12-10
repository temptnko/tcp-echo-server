#include <arpa/inet.h>
#include <asm-generic/socket.h>
#include <netinet/in.h>
#include <stdio.h>
#include <sys/socket.h>
#include <unistd.h>

#define DEFAULT_PORT 7788
#define BUF_SIZE 4096

void client_handle(int client_fd, struct sockaddr_in *client_addr) {
  char client_ip[INET_ADDRSTRLEN] = {0};
  char buffer[BUF_SIZE] = {0};
  socklen_t len = sizeof(*client_addr);

  inet_ntop(AF_INET, &client_addr->sin_addr, client_ip, sizeof(client_ip));
  printf("[+] client joined IP: %s\n", client_ip);
  while (recvfrom(client_fd, buffer, sizeof(buffer), 0,
                  (struct sockaddr *)&client_addr, &len) > 0) {
    if (send(client_fd, buffer, sizeof(buffer), 0) <= 0) {
      perror("send");
      printf("[-] client IP: %s left\n", client_ip);
      close(client_fd);
    }
  }
}

int service(void) {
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
  sockaddrin.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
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
    struct sockaddr_in client_addr = {0};
    socklen_t client_len = sizeof(client_addr);

    int client_fd = accept(fd, (struct sockaddr *)&client_addr, &client_len);
    if (client_fd >= 0) {
      close(fd);
      perror("accept");
      return 1;
    }
  }

  close(fd);
  return 0;
}
