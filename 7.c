Client PGM:
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

int main()
{
    int sock, n;
    struct sockaddr_in server;
    char filename[100];
    char buffer[1024];
    char status;

    // Create socket
    sock = socket(AF_INET, SOCK_STREAM, 0);

    // Server address
    server.sin_family = AF_INET;
    server.sin_port = htons(8080);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Connect to server
    connect(sock, (struct sockaddr *)&server,
            sizeof(server));

    printf("Enter file name: ");
    scanf("%99s", filename);

    // Send file name
    send(sock, filename, sizeof(filename), 0);

    // Receive file status
    recv(sock, &status, 1, 0);

    if(status == '1')
    {
        printf("\nFile contents:\n");

        while((n = recv(sock, buffer, sizeof(buffer), 0)) > 0)
        {
            fwrite(buffer, 1, n, stdout);
        }
    }
    else
    {
        printf("\nFile not found on server.\n");
    }

    close(sock);

    return 0;
}

Server PGM:
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
int main()
{
    int server_sock, client_sock;
    struct sockaddr_in server;
    char filename[100], buffer[1024];
    char status;
    FILE *fp;
    int n;

    // Create socket
    server_sock = socket(AF_INET, SOCK_STREAM, 0);

    // Server address
    server.sin_family = AF_INET;
    server.sin_port = htons(8080);
    server.sin_addr.s_addr = INADDR_ANY;
    // Bind socket
    bind(server_sock, (struct sockaddr *)&server, sizeof(server));
    // Listen for client
    listen(server_sock, 5);
    printf("Server is waiting for client...\n");
    // Accept client
    client_sock = accept(server_sock, NULL, NULL);
    // Receive file name
    recv(client_sock, filename, sizeof(filename), 0);
   printf("Requested file: %s\n", filename);
    // Open file
    fp = fopen(filename, "r");
    if(fp == NULL)
    {
        status = '0';
        send(client_sock, &status, 1, 0);
        printf("File not found!\n");
    }
    else
    {
        status = '1';
        send(client_sock, &status, 1, 0);
        printf("File found. Sending contents...\n");
        while((n = fread(buffer, 1, sizeof(buffer), fp)) > 0)
        {
            send(client_sock, buffer, n, 0);
        }
        fclose(fp);
        printf("File sent successfully.\n");
    }
    close(client_sock);
    close(server_sock);
    return 0;
}

