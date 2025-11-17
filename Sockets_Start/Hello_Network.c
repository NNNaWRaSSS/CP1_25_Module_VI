// hello_network.c
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <unistd.h>

int main() {
    printf("=== Step 1: Socket Creation ===\n");
    
    // Create a TCP socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror(" socket() failed");
        return 1;
    }
    printf("TCP Socket created! File descriptor: %d\n", sockfd);
    
    // Create a UDP socket  
    int udp_sock = socket(AF_INET, SOCK_DGRAM, 0);
    if (udp_sock == -1) {
        perror(" UDP socket() failed");
        close(sockfd);
        return 1;
    }
    printf("UDP Socket created! File descriptor: %d\n", udp_sock);
    
    // Clean up
    close(sockfd);
    close(udp_sock);
    printf(" Sockets closed successfully!\n");
    
    return 0;
}