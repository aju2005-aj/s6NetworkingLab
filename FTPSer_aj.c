#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <fcntl.h>
#include <string.h>
#include <unistd.h>

int main()
{
    struct sockaddr_in clientaddr, serveraddr;
    int serversock, newserversock, clientsize;
    int n, f;
    char filename[100], filedata[300];

    // Create socket
    serversock = socket(AF_INET, SOCK_STREAM, 0);
    if (serversock < 0) {
        perror("Socket creation failed");
        exit(1);
    }

    // Clear server address structure
    bzero((char*)&serveraddr, sizeof(serveraddr));

    serveraddr.sin_family = AF_INET;
	serveraddr.sin_port = htons(5625);
	serveraddr.sin_addr.s_addr = INADDR_ANY;
    // Bind socket
    if (bind(serversock, (struct sockaddr*)&serveraddr, sizeof(serveraddr)) < 0) {
        perror("Bind failed");
        close(serversock);
        exit(1);
    }

    // Listen for connections
    listen(serversock, 5);

    while (1)
    {
        clientsize = sizeof(clientaddr);

        // Accept connection
        newserversock = accept(serversock, (struct sockaddr*)&clientaddr, &clientsize);
        if (newserversock < 0) {
            perror("Accept failed");
            continue;
        }

        // Read filename from client
        n = read(newserversock, filename, sizeof(filename)-1);
        if (n <= 0) {
            close(newserversock);
            continue;
        }

        filename[n] = '\0';

        printf("\nThe requested file from the client is %s\n", filename);

        // Open file correctly
        if ((f = open(filename, O_RDONLY)) == -1)
        {
            printf("File Does Not Exist...\n");
            write(newserversock, "File Not Found", 14);
        }
        else
        {
            // Read file content
            n = read(f, filedata, sizeof(filedata));
            printf("\nThe contents of the file:\n\n");
            write(1, filedata, n);   // Print to server screen

            // Send file to client
            write(newserversock, filedata, n);

            close(f);
        }

        close(newserversock);
    }

    close(serversock);
    return 0;
}