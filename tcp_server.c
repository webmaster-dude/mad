#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
int main(int argc, char *argv[])
{
    int sid, sid1, len;
    char buffer[100];
    struct sockaddr_in s, c
    if(argc < 3) {
        printf("Usage: %s IP PORT\n", argv[0]);
        exit(1);
    }
    sid = socket(AF_INET, SOCK_STREAM, 0);
    s.sin_family = AF_INET;
    s.sin_addr.s_addr = inet_addr(argv[1]);
    s.sin_port = htons(atoi(argv[2]));
    bind(sid, (struct sockaddr *)&s, sizeof(s));
    listen(sid, 5);
    printf("Server waiting...\n");
    len = sizeof(c);
    sid1 = accept(sid, (struct sockaddr *)&c, &len);
    recv(sid1, buffer, sizeof(buffer), 0);
    printf("Received: %s\n", buffer);
    send(sid1, buffer, sizeof(buffer), 0);
    close(sid1);
    close(sid);
    return 0;
}
