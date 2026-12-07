#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>
#include<sys/socket.h>
#include<netinet/in.h>
#include<arpa/inet.h>
int main(int argc,char *argv[])
{
    struct sockaddr_in s;
    int sockid,slen;
    char m1[20],m2[50];
    if(argc<3)
    {
        printf("Usage: %s IP PORT\n",argv[0]);
        exit(1);
    }
    sockid=socket(AF_INET,SOCK_DGRAM,0);
    s.sin_family=AF_INET;
    s.sin_addr.s_addr=inet_addr(argv[1]);
    s.sin_port=htons(atoi(argv[2]));
    printf("Enter request message: ");
    scanf("%19s",m1);
    slen=sizeof(s);
    sendto(sockid,m1,sizeof(m1),0,
    (struct sockaddr*)&s,slen);
    recvfrom(sockid,m2,sizeof(m2),0,
    (struct sockaddr*)&s,&slen);
    printf("Received date and time: %s",m2);
    close(sockid);
    return 0;
}
