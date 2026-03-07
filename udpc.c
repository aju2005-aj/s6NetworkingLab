#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<unistd.h>
#include<arpa/inet.h>
int main(){

int server_socket;
char buffer[1024];
struct sockaddr_in server_addr;
socklen_t addr_size;

server_socket=socket(AF_INET,SOCK_DGRAM,0);

server_addr.sin_family=AF_INET;
server_addr.sin_port=htons(8080);
server_addr.sin_addr.s_addr=INADDR_ANY;

strcpy(buffer,"Hai from client");
sendto(server_socket,buffer,strlen(buffer),0,(struct sockaddr*)&server_addr,sizeof(server_addr));

addr_size=sizeof(server_addr);
recvfrom(server_socket,buffer,sizeof(buffer),0,(struct sockaddr*)&server_addr,&addr_size);

printf("Server says : %s\n",buffer);
}