#include <stdio.h>
#include <sys/socket.h>
#include <unistd.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <stdlib.h>

int main(int argc, char *argv[])
{
    if (argc != 3) {
        printf("Usage: ./portScanner <ip> <port>\n");
        return 1;
    }
    printf("Port Chosen: %s\n", argv[2]);

    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1)
    {
        perror("socket");
        return 1;
    }
    int port = strtol(argv[2], NULL, 10);
    struct sockaddr_in target = {0};
    target.sin_family = AF_INET;
    target.sin_port = htons(port);
    inet_pton(AF_INET, argv[1], &target.sin_addr);

    if (connect(sock, (struct sockaddr *)&target, sizeof(target)) == 0)
    {
        printf("The port %d is open and Connected\n", port);
    }
    else
    {
        perror("");
    }

    close(sock);

    return 0;
}
