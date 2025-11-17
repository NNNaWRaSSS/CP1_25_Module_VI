// echo_server.c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8888
#define BUFFER_SIZE 1024

int main() {
    printf("=== Step 4: UDP Echo Server ===\n");
    
    // Create UDP socket
    int sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sockfd < 0) {
        perror("Socket creation failed");
        return 1;
    }
    
    // Bind to port
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = INADDR_ANY; // Listen on all interfaces
    
    if (bind(sockfd, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        close(sockfd);
        return 1;
    }
    
    printf("Echo server listening on port %d\n", PORT);
    printf("Waiting for messages...\n");
    
    while (1) {
        struct sockaddr_in client_addr;
        socklen_t client_len = sizeof(client_addr);
        char buffer[BUFFER_SIZE];
        
        // Receive message
        int bytes_received = recvfrom(sockfd, buffer, BUFFER_SIZE-1, 0,
                                     (struct sockaddr*)&client_addr, &client_len);
        
        if (bytes_received < 0) {
            perror("recvfrom failed");
            continue;
        }
        
        buffer[bytes_received] = '\0';
        
        // Get client info
        char client_ip[INET_ADDRSTRLEN];
        inet_ntop(AF_INET, &client_addr.sin_addr, client_ip, INET_ADDRSTRLEN);
        
        printf("📨 Received from %s:%d - '%s' (%d bytes)\n", 
               client_ip, ntohs(client_addr.sin_port), buffer, bytes_received);
        
        // Echo back
        int bytes_sent = sendto(sockfd, buffer, bytes_received, 0,
                               (struct sockaddr*)&client_addr, client_len);
        
        if (bytes_sent < 0) {
            perror("sendto failed");
        } else {
            printf("Echoed back %d bytes\n", bytes_sent);
        }
        
        // Exit if received "quit"
        if (strcmp(buffer, "quit") == 0) {
            printf("Shutdown command received. Goodbye!\n");
            break;
        }
    }
    
    close(sockfd);
    return 0;
}