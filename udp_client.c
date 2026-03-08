#include <sys/socket.h>
#include <netinet/in.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <arpa/inet.h>
#include <unistd.h>

int main()
{
    char buf[100];
    int k;
    int sock_desc;
    struct sockaddr_in server;

    // Create socket
    sock_desc = socket(AF_INET, SOCK_DGRAM, 0);
    if (sock_desc == -1)
    {
        printf("Error in socket creation\n");
        return 1;
    }

    // Server configuration
    server.sin_family = AF_INET;
    server.sin_port = htons(3003);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Get input from user
    printf("Enter data to send: ");
    fgets(buf, sizeof(buf), stdin);

    // Send message
    k = sendto(sock_desc, buf, sizeof(buf), 0,
               (struct sockaddr *)&server, sizeof(server));

    if (k == -1)
    {
        printf("Error in sending\n");
        return 1;
    }

    printf("Message sent successfully\n");

    // Close socket
    close(sock_desc);

    return 0;
}