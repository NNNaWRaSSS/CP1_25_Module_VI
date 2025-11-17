#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 9999
#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    char *server_ip = "127.0.0.1"; // Default to localhost
    
    if (argc > 1) {
        server_ip = argv[1];
    }
    
    printf("=== Step 5: TCP Chat Client ===\n");
    printf("Connecting to server: %s:%d\n", server_ip, PORT);
    
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror(" Socket creation failed");
        return 1;
    }
    
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, server_ip, &server_addr.sin_addr);
    
    if (connect(sockfd, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connection failed");
        close(sockfd);
        return 1;
    }
    
    printf("Connected to server!\n");
    printf("ype your messages (type 'exit' to quit):\n\n");
    
    char buffer[BUFFER_SIZE];
    
    while (1) {
        printf("You: ");
        fflush(stdout);
        
        // Get user input
        if (!fgets(buffer, BUFFER_SIZE, stdin)) {
            break;
        }
        
        // Send message to server
        send(sockfd, buffer, strlen(buffer), 0);
        
        // Check for exit command
        if (strcmp(buffer, "exit\n") == 0) {
            printf("Disconnecting...\n");
            break;
        }
        
        // Receive server response
        int bytes_received = recv(sockfd, buffer, BUFFER_SIZE-1, 0);
        if (bytes_received <= 0) {
            printf("Server disconnected\n");
            break;
        }
        
        buffer[bytes_received] = '\0';
        printf("Server: %s\n\n", buffer);
    }
    
    close(sockfd);
    printf("Connection closed. Goodbye!\n");
    return 0;
}