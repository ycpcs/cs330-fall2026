#define _GNU_SOURCE

#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/time.h>
#include <netinet/ip.h>
#include <netinet/ip_icmp.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <limits.h>

unsigned short checksum(unsigned short *data, int len);
void get_host(const char *hostname, char *ip);

int main(int argc, char *argv[])
{
    if (argc != 3)
    {
        fprintf(stderr, "Usage: %s <hostname-or-ip> <number-of-pings>\n", argv[0]);
        return 1;
    }

    int number_pings = atoi(argv[2]);
    if (number_pings <= 0)
    {
        fprintf(stderr, "Number of pings must be a positive integer.\n");
        return 1;
    }

    char ip[100];
    memset(ip, 0x00, sizeof(ip));
    // TODO: If get_host() cannot resolve the name or IP address, print an
    // error and return. Check the contents of ip before creating the socket.
    get_host(argv[1], ip);

    // TODO: Check whether socket() succeeds and print the reason for failure.
    int sock = socket(PF_INET, SOCK_RAW, IPPROTO_ICMP);
    if (sock < 0)
    {
        perror("socket");
        return 1;
    }

    // TODO: Build and initialize the destination sockaddr_in structure.
    // TODO: Set sin_family, sin_port, and sin_addr as needed for AF_INET.
    // TODO: For a hostname, convert ip to sin_addr with inet_pton().
    struct sockaddr_in dest;
    memset(&dest, 0, sizeof(dest));
    dest.sin_family = AF_INET;
    if (inet_pton(AF_INET, ip, &dest.sin_addr) != 1)
    {
        fprintf(stderr, "Invalid IP address: %s\n", ip);
        close(sock);
        return 1;
    }

    // TODO: Use a unique echo ID for this program.
    // TODO: Store the sequence number in each ICMP Echo Request.
    // TODO: Increment the sequence number for every ping sent.
    char packet[64 * sizeof(char)];
    memset(packet, 0x00, sizeof(packet));
    struct icmphdr *hdr = (struct icmphdr *)packet;
    hdr->type = ICMP_ECHO;
    hdr->code = 0;
    hdr->checksum = 0;
    // TODO: Replace this fixed echo ID with a unique process-specific ID.
    hdr->un.echo.id = 10;
    // TODO: Replace this fixed sequence number with a loop counter.
    hdr->un.echo.sequence = 10;

    // TODO: Fill the packet data/payload with useful data, if needed.
    // TODO: Calculate the checksum over the complete ICMP Echo Request.
    // TODO: Store the computed checksum in the ICMP header.
    hdr->checksum = checksum((unsigned short *)hdr, sizeof(packet));

    // TODO: Record the send time immediately before or after sendto().
    // TODO: Print each ping sequence number and destination.
    struct timeval start;
    gettimeofday(&start, NULL);

    // TODO: Check whether sendto() succeeds and print the reason for failure.
    ssize_t sent = sendto(sock, packet, sizeof(packet), 0,
                          (struct sockaddr *)&dest, sizeof(dest));
    if (sent < 0)
    {
        perror("sendto");
        close(sock);
        return 1;
    }

    // TODO: Add a receive timeout of two seconds with SO_RCVTIMEO or select().
    // TODO: In case of a timeout, print a timeout message and continue pinging.
    struct sockaddr_in resp_addr;
    socklen_t addr_len = sizeof(resp_addr);

    char recv[4096];
    ssize_t received = recvfrom(sock, recv, sizeof(recv), 0,
                                (struct sockaddr *)&resp_addr, &addr_len);
    if (received < 0)
    {
        perror("recvfrom");
        close(sock);
        return 1;
    }

    // TODO: Skip the IPv4 header before interpreting the ICMP header.
    // TODO: Verify that this packet is an ICMP Echo Reply.
    // TODO: Verify that the Echo Reply ID and sequence match this request.
    // TODO: Ignore unrelated ICMP packets and keep waiting for a match.
    // TODO: Print ping response details (see a standard ping implementation).
    // TODO: Record the receive time as soon as recvfrom() returns.
    // TODO: Calculate time diff:
    //       RTT = receive time - send time.
    // TODO: Convert the RTT to milliseconds and print it.

    // TODO: Repeat the send, receive, timeout, validation, and RTT steps for
    // every packet in number_pings.
    // TODO: Send no more than number_pings packets.
    // TODO: Wait one second between transmissions for standard ping timing.
    // TODO: For extra credit, track successful replies and calculate packet
    // loss, minimum RTT, maximum RTT, and average RTT.

    close(sock);
    return 0;
}
