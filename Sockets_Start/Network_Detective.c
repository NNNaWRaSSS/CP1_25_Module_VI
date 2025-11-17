// network_detective.c
#include <stdio.h>
#include <ifaddrs.h>
#include <netdb.h>
#include <string.h>

int main() {
    printf("=== Step 2: Network Interface Discovery ===\n");
    
    struct ifaddrs *addresses;
    if (getifaddrs(&addresses) == -1) {
        perror(" getifaddrs failed");
        return 1;
    }
    
    printf(" Network Interfaces Found:\n");
    printf("----------------------------\n");
    
    struct ifaddrs *current = addresses;
    int interface_count = 0;
    
    while (current) {
        if (current->ifa_addr && current->ifa_addr->sa_family == AF_INET) {
            char ap[100];
            getnameinfo(current->ifa_addr, sizeof(struct sockaddr_in),
                       ap, sizeof(ap), 0, 0, NI_NUMERICHOST);
            
            printf("Interface %d:\n", ++interface_count);
            printf("  Name: %s\n", current->ifa_name);
            printf("  IP Address: %s\n", ap);
            printf("----------------------------\n");
        }
        current = current->ifa_next;
    }
    
    freeifaddrs(addresses);
    
    if (interface_count == 0) {
        printf("No IPv4 interfaces found!\n");
    } else {
        printf("Found %d network interfaces\n", interface_count);
    }
    
    return 0;
}