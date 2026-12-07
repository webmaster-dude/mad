#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
int main(int argc, char *argv[])
{
    int sockid;
    char m1[100], m2[100];
    struct sockaddr_in s;
    if(argc < 3) {
        printf("Usage: %s IP PORT\n", argv[0]);
        exit(1);
    }
    sockid = socket(AF_INET, SOCK_STREAM, 0);
    s.sin_family = AF_INET;
    s.sin_addr.s_addr = inet_addr(argv[1]);
    s.sin_port = htons(atoi(argv[2]));
    connect(sockid, (struct sockaddr *)&s, sizeof(s));
    printf("Enter message: ");
    scanf("%99s", m1);
    send(sockid, m1, sizeof(m1), 0);
    recv(sockid, m2, sizeof(m2), 0);
    printf("Server response: %s\n", m2);
    close(sockid);
    return 0;
}
