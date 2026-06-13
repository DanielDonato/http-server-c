#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netdb.h>
#include <string.h>

int main(void) {
    int status;
    struct addrinfo hints;
    struct addrinfo *res;
    memset(&hints, 0, sizeof(hints));

    hints.ai_family = AF_INET;
    hints.ai_socktype = SOCK_STREAM;
    hints.ai_flags = AI_PASSIVE;

    if ((status = getaddrinfo(NULL, "8080", &hints, &res)) != 0) {
        fprintf(stderr, "erro em getaddrinfo: %s\n",
gai_strerror(status));
        exit(-1);
    }

    int socket_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (socket_fd == -1) {
        printf("socket creation failed\n");
        perror("socket");
        exit(-1);
    }

    int result_bind = bind(socket_fd, res->ai_addr, res->ai_addrlen);

    if (result_bind == -1) {
        printf("bind failed\n");
        perror("bind");
        exit(-1);
    }

    int listen_result = listen(socket_fd, 5);

    if (listen_result == -1) {
        printf("Listen failed\n");
        perror("Listen");
        exit(-1);
    }

    struct sockaddr_storage their_addr;
    socklen_t addr_size = sizeof their_addr;
    int new_fd = accept(socket_fd, (struct sockaddr*)&their_addr, &addr_size);

    int max_len = 1000;
    char http_request[max_len];
    int num_bytes = recv(new_fd, http_request, max_len, 0);
    printf("num_bytes = %d\n", num_bytes);

    for (int i = 0; i < num_bytes; i++) {
        if (http_request[i] == '\r') continue;
        putchar(http_request[i]);
    }

    char *body = "<html><body><h1>Hello world</h1></body></html>";
    int body_len = strlen(body);

    char response[1024];
    int response_len = snprintf(response, sizeof(response),
        "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\nContent-Length: %d\r\n\r\n%s", body_len, body);

    printf("%s\n", response);
    int bytes_sent = send(new_fd, response, response_len, 0);
}
