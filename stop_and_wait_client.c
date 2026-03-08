#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

typedef struct packet{
    char data[1024];
} Packet;

typedef struct frame{
    int frame_kind;   // ACK:0, SEQ:1 FIN:2
    int sq_no;
    int ack;
    Packet packet;
} Frame;

int main()
{
    int port = 8080;   // Port included directly

    int sock_desc, temp_sock_desc;
    struct sockaddr_in server;
    socklen_t len;

    char buf[1024];

    Frame frame_send;
    Frame frame_recv;

    int frame_id = 0;
    int ack_recv = 1;

    /* Create UDP socket */
    sock_desc = socket(AF_INET, SOCK_DGRAM, 0);

    if(sock_desc < 0)
    {
        printf("Socket creation failed\n");
        exit(1);
    }

    memset(&server, 0, sizeof(server));

    server.sin_family = AF_INET;
    server.sin_port = htons(port);
    server.sin_addr.s_addr = inet_addr("127.0.0.1"); // IP address

    len = sizeof(server);

    while(1)
    {
        if(ack_recv == 1)
        {
            frame_send.sq_no = frame_id;
            frame_send.frame_kind = 1;
            frame_send.ack = 0;

            printf("Enter Data: ");
            scanf("%s", buf);

            strcpy(frame_send.packet.data, buf);

            sendto(sock_desc,
                   &frame_send,
                   sizeof(Frame),
                   0,
                   (struct sockaddr*)&server,
                   len);

            printf("[+] Frame Sent\n");
        }

        temp_sock_desc = recvfrom(sock_desc,
                                  &frame_recv,
                                  sizeof(Frame),
                                  0,
                                  (struct sockaddr*)&server,
                                  &len);

        if(temp_sock_desc > 0 &&
           frame_recv.ack == frame_id + 1)
        {
            printf("[+] ACK Received\n");
            ack_recv = 1;
            frame_id++;
        }
        else
        {
            printf("[-] ACK Not Received\n");
            ack_recv = 0;
        }
    }

    close(sock_desc);
    return 0;
}