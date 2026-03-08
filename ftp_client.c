#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <string.h>
#include <arpa/inet.h>

int main()
{
    FILE *fp;
    int sock_desc, k;
    char name[100], buf[100], fname[100];
    struct sockaddr_in server;

    int port = 3003;   // Port included directly

    /* Create socket */
    sock_desc = socket(AF_INET, SOCK_STREAM, 0);

    if(sock_desc < 0)
    {
        printf("Error in socket creation\n");
        exit(0);
    }

    printf("Socket created\n");

    /* Server configuration */
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = inet_addr("127.0.0.1");
    server.sin_port = htons(port);

    /* Connect to server */
    if(connect(sock_desc, (struct sockaddr *)&server, sizeof(server)) < 0)
    {
        printf("Error in connection\n");
        exit(0);
    }

    printf("Connected to server\n");

    /* Get file names */
    printf("Enter the existing file name: ");
    scanf("%s", name);

    printf("Enter the new file name: ");
    scanf("%s", fname);

    fp = fopen(fname, "w");

    /* Send requested file name */
    send(sock_desc, name, sizeof(name), 0);

    while(1)
    {
        memset(buf, 0, sizeof(buf));

        k = recv(sock_desc, buf, sizeof(buf), 0);

        if(k <= 0)
            break;

        buf[k] = '\0';

        if(strcmp(buf, "error") == 0)
        {
            printf("File is not available\n");
            break;
        }

        if(strcmp(buf, "completed") == 0)
        {
            printf("File transfer completed\n");
            break;
        }

        printf("%s", buf);
        fprintf(fp, "%s", buf);
    }

    fclose(fp);
    close(sock_desc);

    return 0;
}