#include<stdio.h>
#include<string.h>
#include<stdlib.h>
#include<arpa/inet.h>
#include<unistd.h>
int main(){

int server_socket;
char buffer[1024];
struct sockaddr_in server_addr;
socklen_t addr_size;

server_socket=socket(AF_INET,SOCK_STREAM,0);

server_addr.sin_family=AF_INET;
server_addr.sin_port=htons(8080);
server_addr.sin_addr.s_addr=INADDR_ANY;



connect(server_socket,(struct sockaddr*)&server_addr,sizeof(server_addr));

strcpy(buffer,"Hello from client");
send(server_socket,buffer,strlen(buffer),0);

recv(server_socket,buffer,sizeof(buffer),0);
printf("Server says: %s\n",buffer);

close(server_socket);
}