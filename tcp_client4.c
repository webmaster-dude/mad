#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>
#include<string.h>
#include<sys/socket.h>
#include<netinet/in.h>
#include<arpa/inet.h>

int main(int argc,char *argv[])
{
    struct sockaddr_in s;
    int sockid,rval;
    char m[100];

    if(argc<3)
    {
        printf("Usage: %s IP PORT\n",argv[0]);
        exit(1);
    }

    sockid=socket(AF_INET,SOCK_STREAM,0);

    if(sockid==-1)
    {
        perror("SOCKET ERROR");
        exit(1);
    }

    s.sin_family=AF_INET;
    s.sin_addr.s_addr=inet_addr(argv[1]);
    s.sin_port=htons(atoi(argv[2]));

    rval=connect(sockid,
    (struct sockaddr*)&s,sizeof(s));

    if(rval==-1)
    {
        perror("CONNECTION ERROR");
        close(sockid);
        exit(1);
    }

    rval=recv(sockid,m,sizeof(m)-1,0);

    if(rval>0)
    {
        m[rval]='\0';
        printf("Server response is: %s\n",m);
    }

    close(sockid);
    return 0;
}
