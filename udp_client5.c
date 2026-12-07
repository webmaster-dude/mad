#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<unistd.h>
#include<sys/socket.h>
#include<netinet/in.h>
#include<arpa/inet.h>
int main(int argc,char *argv[])
{
    struct sockaddr_in s;
    int rval,sockid,slen;
    char m1[20],m2[50];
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
    printf("Enter request message: ");
    scanf("%19s",m1);
    slen=sizeof(s);
    rval=sendto(sockid,m1,sizeof(m1),0,
    (struct sockaddr*)&s,slen);
    if(rval==-1)
    {
        perror("SEND ERROR");
        exit(1);
    }
    printf("Message sent successfully\n");
    rval=recvfrom(sockid,m2,sizeof(m2)-1,0,
    (struct sockaddr*)&s,(socklen_t*)&slen);
    if(rval==-1)
    {
        perror("RECEIVE ERROR");
        exit(1);
    }
    m2[rval]='\0';
    printf("Message received is: %s\n",m2);
    close(sockid);
    return 0;
}
