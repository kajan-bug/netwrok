#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <unistd.h>
#include <arpa/inet.h>

typedef struct packet{
    char data[1024];
} Packet;

typedef struct frame{
    int frame_kind;   // ACK:0, SEQ:1, FIN:2
    int sq_no;
    int ack;
    Packet packet;
} Frame;

int main()
{
    int port = 8080;

    int sock_desc, temp_sock_desc;
    struct sockaddr_in server, client;
    socklen_t len;

    Frame frame_recv;
    Frame frame_send;

    int frame_id = 0;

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
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    /* Bind socket */
    if(bind(sock_desc, (struct sockaddr*)&server, sizeof(server)) < 0)
    {
        printf("Bind failed\n");
        exit(1);
    }

    printf("Server started on port %d\n", port);

    len = sizeof(client);

    while(1)
    {
        temp_sock_desc = recvfrom(sock_desc, &frame_recv,sizeof(Frame),0,(struct sockaddr*)&client, &len);

        if(temp_sock_desc > 0 &&
           frame_recv.frame_kind == 1 &&
           frame_recv.sq_no == frame_id)
        {
            printf("[+] Frame Received: %s\n", frame_recv.packet.data);

            frame_send.frame_kind = 0;
            frame_send.sq_no = 0;
            frame_send.ack = frame_recv.sq_no + 1;

            sendto(sock_desc,
                   &frame_send,
                   sizeof(Frame),
                   0,
                   (struct sockaddr*)&client,
                   len);

            printf("[+] ACK Sent\n");

            frame_id++;
        }
        else
        {
            printf("[!] Frame Not Received\n");
        }
    }

    close(sock_desc);
    return 0;
}