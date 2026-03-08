#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <sys/time.h>
#include <netinet/in.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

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

    if(bind(s_sock, (struct sockaddr *)&server, sizeof(server)) == -1)
    {
        printf("Binding failed\n");
        return 0;
    }

    printf("\nServer Up\nGo Back N (n=3) sending 10 messages\n\n");

    listen(s_sock, 10);

    add = sizeof(other);

    c_sock = accept(s_sock, (struct sockaddr *)&other, &add);

    char msg[50] = "server message :";
    char buff[50];
    char buff2[60];

    fd_set set1, set2;
    struct timeval timeout1, timeout2;

    int rv1, rv2;

    int i = -1;

qq:
    i = i + 1;

    memset(buff, 0, sizeof(buff));
    memset(buff2, 0, sizeof(buff2));

    strcpy(buff2, msg);
    buff2[strlen(buff2)] = i + '0';
    buff2[strlen(buff2)] = '\0';

    printf("Message sent to client: %s\n", buff2);
    write(c_sock, buff2, sizeof(buff2));

    usleep(1000);

    i = i + 1;

    memset(buff2, 0, sizeof(buff2));

    strcpy(buff2, msg);
    buff2[strlen(buff2)] = i + '0';

    printf("Message sent to client: %s\n", buff2);
    write(c_sock, buff2, sizeof(buff2));

    usleep(1000);

    i = i + 1;

qqq:

    memset(buff2, 0, sizeof(buff2));

    strcpy(buff2, msg);
    buff2[strlen(buff2)] = i + '0';

    printf("Message sent to client: %s\n", buff2);
    write(c_sock, buff2, sizeof(buff2));

    FD_ZERO(&set1);
    FD_SET(c_sock, &set1);

    timeout1.tv_sec = 2;
    timeout1.tv_usec = 0;

    rv1 = select(c_sock + 1, &set1, NULL, NULL, &timeout1);

    if(rv1 == -1)
        perror("select error");

    else if(rv1 == 0)
    {
        printf("Timeout at message %d → Go Back\n", i);
        i = i - 3;
        goto qq;
    }

    else
    {
        read(c_sock, buff, sizeof(buff));
        printf("Message from Client: %s\n", buff);

        i++;

        if(i <= 9)
            goto qqq;
    }

qq2:

    FD_ZERO(&set2);
    FD_SET(c_sock, &set2);

    timeout2.tv_sec = 3;
    timeout2.tv_usec = 0;

    rv2 = select(c_sock + 1, &set2, NULL, NULL, &timeout2);

    if(rv2 == -1)
        perror("select error");

    else if(rv2 == 0)
    {
        printf("Timeout on last frames → Go Back\n");

        i = i - 2;

        memset(buff2, 0, sizeof(buff2));
        strcpy(buff2, msg);
        buff2[strlen(buff2)] = i + '0';

        write(c_sock, buff2, sizeof(buff2));

        usleep(1000);

        i++;

        memset(buff2, 0, sizeof(buff2));
        strcpy(buff2, msg);
        buff2[strlen(buff2)] = i + '0';

        write(c_sock, buff2, sizeof(buff2));

        goto qq2;
    }

    else
    {
        read(c_sock, buff, sizeof(buff));
        printf("Message from Client: %s\n", buff);

        memset(buff, 0, sizeof(buff));

        read(c_sock, buff, sizeof(buff));
        printf("Message from Client: %s\n", buff);
    }

    close(c_sock);
    close(s_sock);

    return 0;
}