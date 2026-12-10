#include <arpa/inet.h>
#include <asm-generic/socket.h>
#include <netinet/in.h>
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

#define DEFAULT_PORT 7788
#define BUFFER_SIZE 128

void client_handle(int client_fd, struct sockaddr_in *client_addr) {
  char client_ip[INET_ADDRSTRLEN] = {0};
  char buffer[BUFFER_SIZE] = {0};
  socklen_t len = sizeof(*client_addr);
  ssize_t n;
  int client_port = ntohs(client_addr->sin_port);

  inet_ntop(AF_INET, &client_addr->sin_addr, client_ip, sizeof(client_ip));
  printf("[+] client joined IP: %s:%d\n", client_ip, client_port);
  while ((n = recvfrom(client_fd, buffer, sizeof(buffer), 0,
                       (struct sockaddr *)&client_addr, &len)) > 0) {
    ssize_t sent = 0;
    while (n > sent) {
      ssize_t s = send(client_fd, buffer, sizeof(buffer), 0);
      if (s <= 0)
        goto done;
      sent += s;
      memset(buffer, 0, sizeof(buffer));
    }
  }
done:
  printf("[-] client disconnected %s:%d\n", client_ip, client_port);
  close(client_fd);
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
    if (client_fd == -1) {
      close(fd);
      perror("accept");
      return 1;
    }
    client_handle(client_fd, &client_addr);
  }

  close(fd);
  return 0;
}
