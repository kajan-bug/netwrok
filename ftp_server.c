#include <sys/socket.h>
#include <netinet/in.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>

int main()
{
    char buf[100];
    char fileread[100];
    int k;
    socklen_t len;
    int sock_desc, temp_sock_desc;
    struct sockaddr_in server, client;

    FILE *fp;

    int port = 3003;   // Port included directly

    /* Create socket */
    sock_desc = socket(AF_INET, SOCK_STREAM, 0);

    if(sock_desc == -1)
    {
        printf("Error in socket creation\n");
        return 1;
    }

    printf("Socket created\n");

    /* Server configuration */
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(port);

    /* Bind socket */
    k = bind(sock_desc, (struct sockaddr *)&server, sizeof(server));

    if(k == -1)
    {
        printf("Error in binding\n");
        return 1;
    }

    printf("Bind successful on port %d\n", port);

    /* Listen */
    k = listen(sock_desc, 5);

    if(k == -1)
    {
        printf("Error in listening\n");
        return 1;
    }

    printf("Server waiting for connection...\n");

    /* Accept connection */
    len = sizeof(client);

    temp_sock_desc = accept(sock_desc, (struct sockaddr *)&client, &len);

    if(temp_sock_desc == -1)
    {
        printf("Error in accepting connection\n");
        return 1;
    }

    printf("Client connected\n");

    /* Receive file name */
    memset(buf, 0, sizeof(buf));

    k = recv(temp_sock_desc, buf, sizeof(buf), 0);

    if(k == -1)
    {
        printf("Error receiving filename\n");
        return 1;
    }

    printf("Client requested file: %s\n", buf);

    /* Open file */
    fp = fopen(buf, "r");

    if(fp == NULL)
    {
        send(temp_sock_desc, "error", 5, 0);
        printf("File not found\n");
    }
    else
    {
        while(fgets(fileread, sizeof(fileread), fp))
        {
            send(temp_sock_desc, fileread, sizeof(fileread), 0);
        }

        send(temp_sock_desc, "completed", 9, 0);

        fclose(fp);
    }

    /* Close sockets */
    close(temp_sock_desc);
    close(sock_desc);

    return 0;
}