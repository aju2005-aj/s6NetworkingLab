#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<unistd.h>
#include<arpa/inet.h>
int main(){

int server_socket,client_socket;
char buffer[1024];
struct sockaddr_in server_addr,client_addr;
socklen_t addr_size;

server_socket=socket(AF_INET,SOCK_STREAM,0);

server_addr.sin_family=AF_INET;
server_addr.sin_port=htons(8080);
server_addr.sin_addr.s_addr=INADDR_ANY;

bind(server_socket,(struct sockaddr*)&server_addr,sizeof(server_addr));

listen(server_socket,5);
printf("Server listening on port 8080.....\n");

addr_size=sizeof(server_addr);
client_socket=accept(server_socket,(struct sockaddr*)&server_addr,&addr_size);
printf("Conneted\n");

recv(client_socket,buffer,sizeof(buffer),0);
printf("Client says: %s",buffer);

strcpy(buffer,"hai from server\n");
send(client_socket,buffer,strlen(buffer),0);

close(server_socket);
close(client_socket);

return 0;
}