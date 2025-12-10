#include <netinet/in.h>
#include <stdbool.h>
#include <stdio.h>
#include <string.h>
#include <sys/_types/_ssize_t.h>
#include <sys/socket.h>
#include <unistd.h>

int handle_client(int client_socket) {
  ssize_t n = 0;
  char buffer[1024];
  const char *hello = "HTTP/1.0 200 OK\r\n\r\n<h1>Hello, World!</h1>";
  for (;;) {

    memset(buffer, 0, sizeof(buffer));
    n = read(client_socket, buffer, sizeof(buffer) - 1);
    if (n < 0) {
      perror("read(client)");
      return -1;
    }
    if (n == 0) {
      printf("connection closed\n");
      return 0;
    }
    printf("\n---\n");
    printf("REQUEST:\n%s", buffer);
    (void)write(client_socket, hello, strlen(hello));
    close(client_socket);
  }
  printf("\n---\n");

  return 0;
}

int main(void) {
  /* Declaration */
  int enabled = true;
  int rc = 0;
  int PORT = 6969;
  struct sockaddr_in bind_addr;
  int tcp_socket = socket(AF_INET,     /* IPv4 */
                          SOCK_STREAM, /* TCP */
                          0);

  /* Error Handling */
  if (tcp_socket == -1) {
    perror("socket()");
    return 1;
  }
  printf("socket created\n");

  (void)setsockopt(tcp_socket, SOL_SOCKET, SO_REUSEADDR, &enabled,
                   sizeof(enabled));

  /* Binding Socket */
  memset(&bind_addr, 0, sizeof(bind_addr));
  bind_addr.sin_port = htons(PORT);
  bind_addr.sin_family = AF_INET;
  bind_addr.sin_addr.s_addr = INADDR_ANY;

  rc = bind(tcp_socket, (const struct sockaddr *)&bind_addr, sizeof(bind_addr));

  if (rc < 0) {
    perror("bind()");
    goto exit;
  }
  printf("bind successful\n");

  /* Listen */
  rc = listen(tcp_socket, SOMAXCONN); // Using SOMAXCONN for max backlog
  if (rc < 0) {
    perror("listen()");
    goto exit;
  }
  printf("listening...\n");

  /* Checking constantly for connection requests */
  for (;;) {
    printf("waiting for connection...\n");
    int client_socket = accept(tcp_socket, NULL, NULL);
    printf("got connection\n");
    handle_client(client_socket);
    /* ignoring errors */
  }

exit:
  close(tcp_socket);
}
