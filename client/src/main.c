#include <netinet/in.h>
#include <stdio.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>

#define SERVER_PORT 7788
#define BUFFER_SIZE 128

int main(void) {
  int client_fd = socket(AF_INET, SOCK_STREAM, 0);
  ssize_t n = 0;
  if (client_fd <= 0)
    return 1;

  struct sockaddr_in addr = {0};
  addr.sin_family = AF_INET;
  addr.sin_port = SERVER_PORT;
  addr.sin_addr.s_addr = htonl(INADDR_ANY);
  if (connect(client_fd, (struct sockaddr *)&addr, sizeof(addr)) != 0) {
    close(client_fd);
    perror("connect");
    return 1;
  }
  while (1) {
    char buffer[BUFFER_SIZE] = {0};
    if (fgets(buffer, sizeof buffer, stdin) != NULL) {
      if (sendto(client_fd, buffer, sizeof(buffer), 0, (struct sockaddr *)&addr,
                 sizeof(addr)) <= 0) {
        close(client_fd);
        perror("sendto");
        return 1;
      }
      ssize_t sent = 0;
      socklen_t addr_len = sizeof(addr);
      n = recvfrom(client_fd, buffer, sizeof(buffer), 0,
                   (struct sockaddr *)&addr, &addr_len);
      if (n < sent) {
        close(client_fd);
        perror("recvfrom");
        return 1;
      }
      printf("server: %s\n", buffer);
    }
  }
  close(client_fd);
  return 0;
}
