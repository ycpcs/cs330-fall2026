---
layout: default
course_number: CS330
title: "Analyzing Operational Technology Packet Captures"
---

---

## CS 330: Operational Technology PCAP Analysis

## Due: Thursday, December 10, 2026 by 11:59 PM

---

## Objective

In this exercise, you will inspect six operational technology packet captures with Wireshark. The captures demonstrate how industrial devices discover peers, exchange configuration and status information, synchronize time, and transfer process data.

Download [PCAPs.zip](files/PCAPs.zip), extract the archive, and open each capture in Wireshark. For each packet capture, find the packets that contain the information requested below.

## PCAP_1

1. What IP addresses are involved in the conversation?
2. Which IP address is requesting information?
3. Which IP address is responding with the information?
4. What protocol is used for this conversation?
5. What network port is used for this conversation?
6. What data is returned in the response?
7. Approximately how frequently is the requested data polled?

## PCAP_2

8. What IP addresses are involved in the conversation?
9. What protocol is used for this conversation?
10. What network port is used for this conversation?
11. What is the device model name?
12. What is the firmware revision?

## PCAP_3

13. What IP addresses are involved in the conversation?
14. What protocol is used for this conversation?
15. What network port is used for this conversation?
16. What function code initiates a cold restart?
17. What function code initiates a warm restart?

## PCAP_4

18. Which IP address sends the EtherNet/IP ListIdentity request?
19. Which IP address sends the EtherNet/IP ListIdentity response?
20. What Vendor ID appears in the ListIdentity response?
21. What Product Name appears in the ListIdentity response?
22. What Revision appears in the ListIdentity response?

## PCAP_5

23. Which IP address requests a time update?
24. What DNS name is used for the time server?
25. What is the IP address of the NTP server?
26. What Transmit Timestamp does the requester send with the NTP request?
27. What Root Delay appears in the NTP response from the server?

## PCAP_6

28. What IP addresses are involved in this conversation?
29. What protocol is used for this conversation?
30. What network port is used for this conversation?
31. What Requested Packet Interval (RPI) appears in the CIP Connection Manager Forward Open packet?
32. What Originator Vendor ID appears in the CIP Connection Manager Forward Open packet?
33. What is the T->O (Target to Originator) Connection ID?
34. What data is carried in the T->O (Target to Originator) direction?
35. What is the O->T (Originator to Target) Connection ID?
36. What data is carried in the O->T (Originator to Target) direction?


## Submission Instructions

Post your answers in [Marmoset](https://cs.ycp.edu/marmoset) by the scheduled due date.

Please submit:

- answers to all 36 questions,
- one screenshot showing relevant packet details for each capture,
- a short explanation of how you found the answer for at least one question from each capture.

Label every answer with its question number and include the exact value shown in Wireshark. Do not include unrelated or private network traffic in screenshots.
