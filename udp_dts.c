#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>
#include<sys/socket.h>
#include<netinet/in.h>
#include<arpa/inet.h>
#include<time.h>
int main(int argc,char *argv[])
{
    int sockid,rval,clen;
    char buffer[20],smsg[50];
    time_t t;
    struct sockaddr_in s,c;
    if(argc<3)
    {
        printf("Usage: %s IP PORT\n",argv[0]);
        exit(1);
    }
    sockid=socket(AF_INET,SOCK_DGRAM,0);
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
    recvfrom(sockid,buffer,sizeof(buffer),0,
    (struct sockaddr*)&c,&clen);
    printf("Request received: %s\n",buffer);
    time(&t);
    snprintf(smsg,sizeof(smsg),"%s",ctime(&t));
    sendto(sockid,smsg,sizeof(smsg),0,
    (struct sockaddr*)&c,clen);
    printf("Date and time sent successfully\n");
    close(sockid);
    return 0;
}
