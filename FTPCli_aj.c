
#include<stdio.h>
#include<sys/types.h>
#include<sys/stat.h>
#include<sys/socket.h>
#include<netinet/in.h>
#include<arpa/inet.h>
#include<fcntl.h>
#include<string.h>
#include<netdb.h>
#include<stdlib.h>
#include<unistd.h>

int main()
{
    int clientstock,rdret,length;
    char filename[100],filedata[300];
    struct sockaddr_in serveaddr;

    bzero((char*)&serveaddr,sizeof(serveaddr));
    serveaddr.sin_family=AF_INET;
    serveaddr.sin_port=htons(5625);
    inet_pton(AF_INET,"127.0.0.1",&serveaddr.sin_addr);
    clientstock=socket(AF_INET,SOCK_STREAM,0);
    if(clientstock<0){
        perror("Socket creation failed ");
        exit(1);
    }
    if(connect(clientstock,(struct sockaddr*)&serveaddr,sizeof(serveaddr))<0){
        perror("Error: Cannot connect");
        close(clientstock);
        exit(1);
    }
    printf("Enter the name of the file: ");
    scanf("%99s",filename);
    length=strlen(filename);
    write(clientstock,filename,length);
    rdret=read(clientstock,filedata,sizeof(filedata)-1);
    if(rdret<0){
        perror("Read failed");
        close(clientstock);
        exit(1);
    }
    filedata[rdret]='\0';
    printf("%s\n",filedata);
    close(clientstock);
    return 0;
}