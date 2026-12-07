#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>
#include<sys/socket.h>
#include<netinet/in.h>
#include<arpa/inet.h>
int main(int argc,char *argv[])
{
    int sockid,rval;
    char m1[20],m2[20]={0};
    struct sockaddr_in s;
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
    rval=connect(sockid,(struct sockaddr*)&s,sizeof(s));
    if(rval==-1)
    {
        perror("CONNECTION ERROR");
        close(sockid);
        exit(1);
    }
    printf("Enter the request message: ");
    scanf("%19s",m1);
    send(sockid,m1,sizeof(m1),0);
    printf("Message sent successfully\n");
    rval=recv(sockid,m2,sizeof(m2)-1,0);
    if(rval>0)
    {
        m2[rval]='\0';
        printf("Server response is: %s\n",m2);
    }
    close(sockid);
    return 0;
}
