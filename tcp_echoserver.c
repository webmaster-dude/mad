#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>
#include<sys/types.h>
#include<sys/socket.h>
#include<netinet/in.h>
#include<arpa/inet.h>
int main(int argc,char *argv[])
{
    int sid,sid1,rval,clen;
    struct sockaddr_in s,c;
    char buffer[20]={0};
    if(argc<3)
    {
        printf("Usage: %s IP PORT\n",argv[0]);
        exit(1);
    }
    sid=socket(AF_INET,SOCK_STREAM,0);
    if(sid==-1)
    {
        perror("SOCKET ERROR");
        exit(1);
    }
    s.sin_family=AF_INET;
    s.sin_addr.s_addr=inet_addr(argv[1]);
    s.sin_port=htons(atoi(argv[2]));
    rval=bind(sid,(struct sockaddr*)&s,sizeof(s));
    if(rval==-1)
    {
        perror("BIND ERROR");
        exit(1);
    }
    listen(sid,5);
    printf("Server waiting for client...\n");
    clen=sizeof(c);
    sid1=accept(sid,(struct sockaddr*)&c,
                (socklen_t*)&clen);
    if(sid1==-1)
    {
        perror("ACCEPT ERROR");
        exit(1);
    }
    rval=recv(sid1,buffer,sizeof(buffer)-1,0);
    if(rval>0)
    {
        buffer[rval]='\0';
        printf("Client message: %s\n",buffer);
        send(sid1,buffer,rval,0);
        printf("Response sent\n");
    }
    close(sid1);
    close(sid);
    return 0;
}
