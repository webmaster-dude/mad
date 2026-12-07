#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>
#include<sys/socket.h>
#include<netinet/in.h>
#include<arpa/inet.h>
int main(int argc,char *argv[])
{
    int sid,sid1,rval,itr,i,clen;
    struct sockaddr_in s,c;
    char buffer[20];
    if(argc<3)
    {
        printf("Usage: %s IP PORT\n",argv[0]);
        exit(1);
    }
    printf("Enter number of clients to serve: ");
    scanf("%d",&itr);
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
        close(sid);
        exit(1);
    }
    listen(sid,5);
    for(i=1;i<=itr;i++)
    {
        clen=sizeof(c);
        sid1=accept(sid,(struct sockaddr*)&c,
                    (socklen_t*)&clen);
        if(sid1==-1)
        {
            perror("ACCEPT ERROR");
            continue;
        }
        rval=recv(sid1,buffer,sizeof(buffer)-1,0);
        if(rval>0)
        {
            buffer[rval]='\0';
            printf("Client request is: %s\n",buffer);
            send(sid1,buffer,rval,0);
            printf("Response sent\n");
        }
        close(sid1);
    }
    close(sid);
    return 0;
}
