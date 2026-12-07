#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>
#include<sys/socket.h>
#include<netinet/in.h>
#include<arpa/inet.h>
int main(int argc,char *argv[])
{
    int sockid,rval,clen;
    char buffer[20]={0};
    struct sockaddr_in s,c;
    if(argc<3)
    {
        printf("Usage: %s IP PORT\n",argv[0]);
        exit(1);
    }
    sockid=socket(AF_INET,SOCK_DGRAM,0);
    if(sockid==-1)
    {
        perror("SOCKET ERROR");
        exit(1);
    }
    s.sin_family=AF_INET;
    s.sin_addr.s_addr=inet_addr(argv[1]);
    s.sin_port=htons(atoi(argv[2]));
    rval=bind(sockid,(struct sockaddr*)&s,sizeof(s));
    if(rval==-1)
    {
        perror("BIND ERROR");
        exit(1);
    }
    clen=sizeof(c);
    rval=recvfrom(sockid,buffer,sizeof(buffer)-1,0,
    (struct sockaddr*)&c,(socklen_t*)&clen);
    if(rval>0)
    {
        buffer[rval]='\0';
        printf("Request message is: %s\n",buffer);
        sendto(sockid,buffer,rval,0,
        (struct sockaddr*)&c,clen);
        printf("Response sent successfully\n");
    }
    close(sockid);
    return 0;
}
