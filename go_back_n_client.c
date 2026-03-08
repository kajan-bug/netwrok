#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

int main()
{
    int c_sock;

    c_sock = socket(AF_INET, SOCK_STREAM, 0);

    struct sockaddr_in client;

    memset(&client, 0, sizeof(client));

    client.sin_family = AF_INET;
    client.sin_port = htons(9009);
    client.sin_addr.s_addr = inet_addr("127.0.0.1");

    if(connect(c_sock, (struct sockaddr *)&client, sizeof(client)) == -1)
    {
        printf("Connection failed\n");
        return 0;
    }

    printf("\nClient with individual acknowledgement scheme\n\n");

    char msg1[50] = "acknowledgement of :";
    char msg2[50];
    char buff[100];

    int flag = 1;

    for(int i = 0; i <= 9; i++)
    {
        memset(buff, 0, sizeof(buff));
        memset(msg2, 0, sizeof(msg2));

        /* simulate loss */
        if(i == 8 && flag == 1)
        {
            printf("Simulating loss...\n");
            flag = 0;
            read(c_sock, buff, sizeof(buff));
            continue;
        }

        int n = read(c_sock, buff, sizeof(buff));

        if(n <= 0)
            break;

        /* check for out-of-order frame */
        if(buff[strlen(buff) - 1] != i + '0')
        {
            printf("Discarded as out-of-order frame\n");
            i--;
        }
        else
        {
            printf("Message received from server: %s\t%d\n", buff, i);

            printf("Acknowledgement sent for message\n");

            strcpy(msg2, msg1);
            msg2[strlen(msg2)] = i + '0';

            write(c_sock, msg2, sizeof(msg2));
        }
    }

    close(c_sock);

    return 0;
}