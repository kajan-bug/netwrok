#include <sys/socket.h>
#include <netinet/in.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <arpa/inet.h>

int main()
{
    char buf[100];
    int k;
    int sock_desc;
    struct sockaddr_in server;

    // Create socket
    sock_desc = socket(AF_INET, SOCK_STREAM, 0);
    if (sock_desc == -1)
    {
        printf("Error in socket creation\n");
        return 1;
    }

    // Server configuration
    server.sin_family = AF_INET;
    server.sin_port = htons(3003);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Connect to server
    k = connect(sock_desc, (struct sockaddr *)&server, sizeof(server));
    if (k == -1)
    {
        printf("Error in connecting to server\n");
        return 1;
    }

    printf("Enter data to send: ");
    fgets(buf, sizeof(buf), stdin);

    // Send message
    k = send(sock_desc, buf, sizeof(buf), 0);
    if (k == -1)
    {
        printf("Error in sending\n");
        return 1;
    }

    // Close socket
    close(sock_desc);

    return 0;
}