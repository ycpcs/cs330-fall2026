---
layout: default
course_number: CS330
title: "Programming Assignment: Ping and Traceroute using C Raw Sockets"
---

--- --- --- --- --- --- --- --- --- --- --- --- --- --- --- --- --- --- --- --- --- --- --- ---

## CS 330: Ping and Traceroute using C Raw Sockets

## Due: Wednesday, December 9, 2026 by 11:59 PM

## Points: 200

--- --- --- --- --- --- --- --- --- --- --- --- --- --- --- --- --- --- --- --- --- --- --- ---

## Overview

In this assignment, you will implement two network diagnostic tools using C and **raw IPv4 sockets**:

- a ping program that sends ICMP Echo Request messages and waits for Echo Replies, and
- a traceroute program that discovers routers by increasing the IP packet TTL.

There will be no lecture before this assignment. It is meant to be a **work-on-your-own** assignment. Read each step, start with the provided examples, test frequently, and use the references below when you need details.

The assignment may be completed in Linux or WSL. Raw socket programs require elevated privileges. Use `sudo` when running the programs.

---

## Learning Goals

By the end of this assignment, you should be able to:

- construct and send a basic IPv4 ICMP packet,
- compute an Internet checksum,
- receive and interpret ICMP replies,
- use time stamps to measure round-trip time,
- control packet TTL to discover routers,
- resolve hostnames and IP addresses,
- capture and verify network traffic with Wireshark.

---

## Files and References

Download the following starter files:

- [checksum.c](files/checksum.c)
- [get_host.c](files/get_host.c)
- [ping-skeleton.c](files/ping-skeleton.c)

You may create additional files as needed. The skeleton is a starting point, not a complete implementation.

Useful references:

- [RFC 792: Internet Control Message Protocol](https://datatracker.ietf.org/doc/html/rfc792)
- [Linux socket manual](https://linux.die.net/man/2/socket)
- [Linux IP manual](https://www.man7.org/linux/man-pages/man7/ip.7.html)
- [sendto manual](https://linux.die.net/man/3/sendto)
- [recvfrom manual](https://linux.die.net/man/3/recvfrom)
- [gethostbyname manual](https://www.man7.org/linux/man-pages/man3/gethostbyname.3.html)
- [getnameinfo manual](https://www.man7.org/linux/man-pages/man3/getnameinfo.3.html)
- [setsockopt manual](https://linux.die.net/man/3/setsockopt)

Example of setting TTL:

```c
setsockopt(sock, IPPROTO_IP, IP_TTL, &ttl, sizeof(ttl));
```

---

# Part 1: Build a Ping Program

## Step 1: Set Up the Source Files

1. Create a file named `ping.c`.
2. Copy or include the needed code from `ping-skeleton.c`, `checksum.c`, and `get_host.c`.
3. Add `#include` directives for any headers used by your implementation.
4. Make sure you are compiling for the correct platform. This assignment uses Linux/WSL APIs and data structures.

A likely compile command is:

```bash
gcc ping.c checksum.c get_host.c -o ping
```

If your implementation places helper functions in other files, add those files to the compile command.

Before compiling, create `ping.c` from the provided [ping-skeleton.c](files/ping-skeleton.c), for example:

```bash
cp ping-skeleton.c ping.c
gcc ping.c checksum.c get_host.c -o ping
```

If `ping-skeleton.c` is in the `files/` directory, use:

```bash
cp files/ping-skeleton.c ping.c
gcc ping.c files/checksum.c files/get_host.c -o ping
```

## Step 2: Read the Command-Line Arguments

Your program should accept a destination and the number of packets to send.

Example:

```bash
sudo ./ping example.com 10
```

Validate the arguments before using them:

- require a hostname or IPv4 address,
- require a positive number of ping packets,
- print a usage message if the arguments are invalid.

If the first argument is a hostname, resolve it to an IPv4 address. The provided `get_host.c` is a simple example of hostname resolution.

## Step 3: Create a Raw ICMP Socket

Create a raw socket with:

```c
socket(AF_INET, SOCK_RAW, IPPROTO_ICMP)
```

Check the return value. If it is negative, print the error with `perror()` and return with a failure status. Raw sockets may require `sudo`.

## Step 4: Construct an ICMP Echo Request

Create a byte buffer for the ICMP packet. Set the ICMP header fields as follows:

- `type`: `ICMP_ECHO`
- `code`: `0`
- `checksum`: `0` while calculating the checksum
- `id`: a value that identifies this ping program
- `sequence`: a unique sequence number for each packet

You may put a timestamp or payload in the data portion of the packet. Fill the data carefully, then calculate the checksum over the complete ICMP Echo Request.

Use the provided `checksum()` function as is.

After constructing the packet, set the checksum:

```c
hdr->checksum = checksum((unsigned short *)packet, packet_size);
```

## Step 5: Send and Receive a Packet

1. Create a `sockaddr_in` destination address.
2. Use `inet_pton()` or the address returned by hostname resolution.
3. Record the send time immediately before or after `sendto()`.
4. Use `sendto()` to send the ICMP Echo Request.
5. Use `recvfrom()` to receive a reply.

An IPv4 raw ICMP receive buffer will often contain the IPv4 header followed by the ICMP message. Parse past the IP header before interpreting the ICMP header.

For each reply, verify that it contains the Echo Reply you expected:

- ICMP type `ICMP_ECHOREPLY`,
- ICMP code `0`,
- the echo ID matching this program,
- the echo sequence matching the packet sent.

Ignore unrelated ICMP packets rather than treating every received packet as a reply.

## Step 6: Measure RTT

Record the send time and receive time with `gettimeofday()` or `clock_gettime()`.

Calculate:

```text
RTT = receive_time - send_time
```

Convert the difference to milliseconds and print it. Use a consistent time unit for the send and receive values.

## Step 7: Add a Timeout

Do not wait forever for a reply. Give each ping probe a two-second receive timeout.

You may use `setsockopt(SO_RCVTIMEO, ...)` or `select()`. If no matching reply arrives before the deadline, print a timeout message and continue to the next packet.

Network replies can arrive late or from an earlier packet. Check the ID and sequence values before calculating the RTT.

## Step 8: Send 10 Pings

Send 10 Echo Requests unless a command-line argument specifies a different count.

For each ping:

1. increment the sequence number,
2. construct and checksum the packet,
3. send the packet,
4. wait up to two seconds for the matching Echo Reply,
5. print the RTT or timeout,
6. wait for the ping interval before sending the next packet.

Test against a reliable public host. Host firewall policies may block ICMP responses.

---

# Part 2: Build a Traceroute Program

## Step 1: Create the Traceroute Source File

Create `traceroute.c` and use the same hostname resolution, raw socket, checksum, and time-measuring techniques you used for ping.

A likely compile command is:

```bash
gcc traceroute.c checksum.c get_host.c -o traceroute
```

Run it with:

```bash
sudo ./traceroute example.com
```

## Step 2: Set the TTL

Create a raw ICMP socket and set `IP_TTL` for each probe:

```c
int ttl = 1;
setsockopt(sock, IPPROTO_IP, IP_TTL, &ttl, sizeof(ttl));
```

Start at TTL `1` and increase the TTL by `1` after each probe.

## Step 3: Send an Echo Probe

For each TTL, send an ICMP Echo Request to the destination. A router with that TTL will expire the packet and send back an ICMP **Time Exceeded** message.

When you receive a packet:

- parse past the outer IPv4 header,
- verify the ICMP message type,
- use the source address in `recvfrom()` as the responding router's IP address,
- compute RTT from the send and receive timestamps.

A response of type `11` with code `0` means Time Exceeded. An Echo Reply of type `0` means the destination has been reached.

## Step 4: Display the Hop

Print one line for each TTL in a format similar to:

```text
TTL 1: 192.168.1.1 3.20 ms
TTL 2: 10.0.0.1 8.75 ms
TTL 3: destination.example.com (203.0.113.10) 12.40 ms
```

Use `getnameinfo()` or a reverse-DNS lookup to print a hostname when it is available. If reverse DNS fails, print the IP address and continue.

## Step 5: Stop at the Destination

Stop tracing when you receive an ICMP Echo Reply from the destination. You may also set a reasonable maximum TTL, such as `30`, so a traceroute does not run forever.

If a TTL probe receives no response, print `*` or `timeout` for that hop and continue to the next TTL.

---

# Part 3: Test with Wireshark

Complete a capture while running your ping and traceroute programs.

1. Start Wireshark and capture on the active network interface.
2. Run your ping program.
3. Stop pinging, then run your traceroute program.
4. Stop the capture after traceroute finishes.
5. Use filters such as `icmp` and `ip.addr == <destination-ip>` to find the packets.

Verify that:

- ping sends Echo Requests and receives Echo Replies,
- each ICMP Echo packet has a matching ID and sequence,
- traceroute sends probes with TTL values `1`, `2`, `3`, and so on,
- routers return ICMP Time Exceeded messages,
- the destination returns an Echo Reply,
- the RTTs reported by your program are consistent with packet timestamps.

Save the capture in `.pcapng` format.

---

# Discussion Questions

Answer the following questions in a short report:

1. What is the purpose of ICMP, and how does it differ from TCP and UDP?
2. Why do ping and traceroute require raw sockets?
3. Which ICMP fields did you set or parse? How did you verify the checksum?
4. How did you measure RTT, implement the two-second timeout, and match replies to requests?
5. Why does traceroute rely on TTL expiration, and how did you determine the destination was reached?
6. Did every router respond? What might explain missing router responses or unavailable hostnames?
7. How did Wireshark help you confirm that the packet structure, IDs, sequences, and TTL values were correct?
8. Did a later router or destination appear to respond faster than an earlier hop? What could cause RTT values to be inconsistent along a route?

---

# Extra Credit

Optional extensions include:

- print minimum, maximum, and average successful ping RTT,
- calculate and print packet loss percentage,
- wait one second between ping transmissions,
- show reverse-DNS hostnames for ping replies,
- support a configurable maximum traceroute TTL,
- send multiple traceroute probes per hop,
- continue or retry cleanly when a hop does not respond.

Do not add extra features until the required ping and traceroute programs work.

---

# Grading and Submission

Submit to [Marmoset](https://cs.ycp.edu/marmoset) by **Wednesday, December 9, 2026 at 11:59 PM**.

## 1. Code Submission

Submit all source code needed to compile and run both programs. Include:

- `ping.c`,
- `traceroute.c`,
- any helper source and header files,
- the checksum and hostname-resolution code you used.

Your code must compile without modification. Give the exact compile command used in your report.

## 2. Wireshark Capture

Submit a `.pcapng` packet capture containing:

- ICMP Echo Requests,
- matching ICMP Echo Replies,
- traceroute probes with increasing TTL values,
- corresponding ICMP Time Exceeded or destination Echo Reply messages.

Include clear screenshots or a short list of packet numbers showing these packet types.

## 3. Report

Submit answers to the discussion questions and a brief write-up containing:

- your implementation approach,
- compile and run commands,
- sample ping and traceroute output,
- observations during testing,
- errors or permission problems and how you solved them,
- assumptions and platform-specific behavior,
- a list of the files submitted.

Make sure screenshots are readable and show relevant packet details.
