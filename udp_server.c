#include <sys/socket.h>
#include <netinet/in.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>

int main()
{
    char buf[100];
    int k;
    socklen_t len;
    int sock_desc, temp_sock_desc;
    struct sockaddr_in server, client;

    // Create socket
    sock_desc = socket(AF_INET, SOCK_DGRAM, 0);
    if (sock_desc == -1)
    {
        printf("Error in socket creation\n");
        return 1;
    }

    // Server configuration
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(3003);

    // Bind socket
    k = bind(sock_desc, (struct sockaddr *)&server, sizeof(server));
    if (k == -1)
    {
        printf("Error in binding\n");
        return 1;
    }

    printf("UDP Server waiting for datagram...\n");

    len = sizeof(client);

    // Receive message
    memset(buf, 0, sizeof(buf));
    temp_sock_desc = recvfrom(sock_desc, buf, sizeof(buf), 0,
                              (struct sockaddr *)&client, &len);

    if (temp_sock_desc == -1)
    {
        printf("Error in receiving\n");
        return 1;
    }

    printf("Message got from client: %s\n", buf);

    // Close socket
    close(sock_desc);

    return 0;
}