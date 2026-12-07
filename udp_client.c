#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
int main(int argc, char *argv[])
{
    int sockid, len;
    char m1[20], m2[20];
    struct sockaddr_in s;
    if(argc < 3) {
        printf("Usage: %s IP PORT\n", argv[0]);
        exit(1);
    }
    sockid = socket(AF_INET, SOCK_DGRAM, 0);
    s.sin_family = AF_INET;
    s.sin_addr.s_addr = inet_addr(argv[1]);
    s.sin_port = htons(atoi(argv[2]));
    printf("Enter message: ");
    scanf("%19s", m1);
    len = sizeof(s);
    sendto(sockid, m1, sizeof(m1), 0,
           (struct sockaddr *)&s, len);
    recvfrom(sockid, m2, sizeof(m2), 0,
             (struct sockaddr *)&s, &len);
    printf("Received message: %s\n", m2);
    close(sockid);
    return 0;
}
