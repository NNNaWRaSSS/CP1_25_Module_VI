// mini_ping.c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8888
#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <message>\n", argv[0]);
        printf("Example: %s \"Hello UDP!\"\n", argv[0]);
        return 1;
    }
    
    printf("=== Step 3: UDP Message Sender ===\n");
    
    // Create UDP socket
    int sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sockfd < 0) {
        perror("Socket creation failed");
        return 1;
    }
    
    // Setup server address (send to ourselves)
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1"); // localhost
    
    // Send message
    char *message = argv[1];
    int bytes_sent = sendto(sockfd, message, strlen(message), 0,
                           (struct sockaddr*)&server_addr, sizeof(server_addr));
    
    if (bytes_sent < 0) {
        perror(" sendto failed");
        close(sockfd);
        return 1;
    }
    
    printf("Message sent: '%s' (%d bytes)\n", message, bytes_sent);
    
    // Try to receive (will likely fail since no one is listening)
    printf("Waiting for response (will timeout)...\n");
    
    struct sockaddr_in from_addr;
    socklen_t from_len = sizeof(from_addr);
    char buffer[BUFFER_SIZE];
    
    // Set timeout of 2 seconds
    struct timeval tv;
    tv.tv_sec = 2;
    tv.tv_usec = 0;
    setsockopt(sockfd, SOL_SOCKET, SO_RCVTIMEO, &tv, sizeof(tv));
    
    int bytes_received = recvfrom(sockfd, buffer, BUFFER_SIZE-1, 0,
                                 (struct sockaddr*)&from_addr, &from_len);
    
    if (bytes_received < 0) {
        printf(" No response received (expected - no server running)\n");
    } else {
        buffer[bytes_received] = '\0';
        printf("Response received: '%s'\n", buffer);
    }
    
    close(sockfd);
    printf("Practice complete! Next: Create a server to receive messages.\n");
    return 0;
}