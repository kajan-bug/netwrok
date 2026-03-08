#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <sys/time.h>
#include <netinet/in.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <fcntl.h>

void rsendd(int ch, int c_sock)
{
    char buff2[60];
    memset(buff2, 0, sizeof(buff2));

    strcpy(buff2, "reserver message :");
    buff2[strlen(buff2)] = ch + '0';
    buff2[strlen(buff2)] = '\0';

    printf("Resending Message to client: %s\n", buff2);

    write(c_sock, buff2, sizeof(buff2));
    usleep(1000);
}

int main()
{
    int s_sock, c_sock;

    s_sock = socket(AF_INET, SOCK_STREAM, 0);

    struct sockaddr_in server, other;

    memset(&server, 0, sizeof(server));
    memset(&other, 0, sizeof(other));

    server.sin_family = AF_INET;
    server.sin_port = htons(9009);
    server.sin_addr.s_addr = INADDR_ANY;

    socklen_t add;

    if(bind(s_sock, (struct sockaddr*)&server, sizeof(server)) == -1)
    {
        printf("Binding failed\n");
        return 0;
    }

    printf("\nServer Up\nSelective Repeat Scheme\n\n");

    listen(s_sock, 10);

    add = sizeof(other);

    c_sock = accept(s_sock, (struct sockaddr*)&other, &add);

    char buff[50];
    int tot = 0;

    fd_set set1;
    struct timeval timeout1;

    int rv1;

    while(tot < 9)
    {
        int toti = tot;

        /* Send 3 messages (window size = 3) */
        for(int j = toti; j < toti + 3; j++)
        {
            char buff2[60];
            memset(buff2, 0, sizeof(buff2));

            strcpy(buff2, "server message :");
            buff2[strlen(buff2)] = j + '0';
            buff2[strlen(buff2)] = '\0';

            printf("Message sent to client: %s\n", buff2);

            write(c_sock, buff2, sizeof(buff2));

            usleep(1000);
        }

        for(int k = toti; k < toti + 3; k++)
        {
qq:
            FD_ZERO(&set1);
            FD_SET(c_sock, &set1);

            timeout1.tv_sec = 2;
            timeout1.tv_usec = 0;

            rv1 = select(c_sock + 1, &set1, NULL, NULL, &timeout1);

            if(rv1 == -1)
            {
                perror("select error");
            }
            else if(rv1 == 0)
            {
                printf("Timeout for message: %d\n", k);
                rsendd(k, c_sock);
                goto qq;
            }
            else
            {
                read(c_sock, buff, sizeof(buff));

                printf("Message from Client: %s\n", buff);

                if(buff[0] == 'n')
                {
                    printf("Corrupt message ack (msg %d)\n",
                           buff[strlen(buff)-1] - '0');

                    rsendd(buff[strlen(buff)-1] - '0', c_sock);

                    goto qq;
                }
                else
                {
                    tot++;
                }
            }
        }
    }

    close(c_sock);
    close(s_sock);

    return 0;
}