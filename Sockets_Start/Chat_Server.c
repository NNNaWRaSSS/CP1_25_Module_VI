#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 9999
#define BUFFER_SIZE 1024
#define MAX_CLIENTS 5

void handle_client(int client_socket, struct sockaddr_in client_addr) {
    char client_ip[INET_ADDRSTRLEN];
    inet_ntop(AF_INET, &client_addr.sin_addr, client_ip, INET_ADDRSTRLEN);
    
    printf("New client connected: %s:%d\n", 
           client_ip, ntohs(client_addr.sin_port));
    
    char buffer[BUFFER_SIZE];
    
    while (1) {
        int bytes_received = recv(client_socket, buffer, BUFFER_SIZE-1, 0);
        
        if (bytes_received <= 0) {
            printf("Client %s:%d disconnected\n", 
                   client_ip, ntohs(client_addr.sin_port));
            break;
        }
        
        buffer[bytes_received] = '\0';
        
        // Remove newline for clean output
        if (buffer[strlen(buffer)-1] == '\n') {
            buffer[strlen(buffer)-1] = '\0';
        }
        
        printf("[%s:%d] says: %s\n", 
               client_ip, ntohs(client_addr.sin_port), buffer);
        
        // Send acknowledgment
        char response[BUFFER_SIZE];
        snprintf(response, BUFFER_SIZE, "Server received: %s", buffer);
        send(client_socket, response, strlen(response), 0);
        
        // Check for exit command
        if (strcmp(buffer, "exit") == 0) {
            printf("Client %s:%d exited\n", 
                   client_ip, ntohs(client_addr.sin_port));
            break;
        }
    }
    
    close(client_socket);
}

int main() {
    printf("=== Step 5: TCP Chat Server ===\n");
    
    int server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0) {
        perror("Socket creation failed");
        return 1;
    }
    
    // Allow port reuse
    int opt = 1;
    setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));
    
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = INADDR_ANY;
    
    if (bind(server_fd, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        close(server_fd);
        return 1;
    }
    
    if (listen(server_fd, MAX_CLIENTS) < 0) {
        perror("listen failed");
        close(server_fd);
        return 1;
    }
    
    printf("Chat server running on port %d\n", PORT);
    printf("Maximum clients: %d\n", MAX_CLIENTS);
    printf("Waiting for connections...\n\n");
    
    while (1) {
        struct sockaddr_in client_addr;
        socklen_t client_len = sizeof(client_addr);
        
        int client_socket = accept(server_fd, (struct sockaddr*)&client_addr, &client_len);
        if (client_socket < 0) {
            perror("accept failed");
            continue;
        }
        
        // Handle client in main thread (simple version)
        // In real app, you'd use fork() or threads
        handle_client(client_socket, client_addr);
    }
    
    close(server_fd);
    return 0;
}