Sho Nakata

=== OVERVIEW ===
This project implements a three-machine TCP relay system using real network communication (Bridged Adapter in VirtualBox):

- volta-sdsu     → Client-1 (sends original data)
- jason-sdsu     → Server (receives, modifies, forwards)
- license-sdsu   → Client-2 (receives modified data)

The server modifies the received struct as follows:
  • integer × 2
  • character +1 (with 'z' → 'a' wrap-around)
  • float   +1.0

Requirements:
  • Runs on three different machines with unique IPs
  • Prints "Before" and "After" values
  • Shows client IP addresses in connection messages
  • All processes terminate cleanly

=== EXTRA CREDIT IMPLEMENTED ===
- Hostname-based addressing using getaddrinfo() instead of hard-coded IPs
- Clients resolve "jason-sdsu" via DNS (or /etc/hosts entry)
- Modern, IPv6-safe resolution (replaces deprecated gethostbyname())

=== FILES INCLUDED ===
common.h      – Shared header with struct and DNS resolver
server.c      – Relay server (runs on jason-sdsu)
client1.c     – Sender (runs on volta-sdsu)
client2.c     – Receiver (runs on license-sdsu)
setup.sh      – Helper script to compile everything
socket-screenshot.png – Proof of execution on three machines

=== BUILD INSTRUCTIONS ===
Run in each VM's /mnt/shared directory:
  gcc -o server   server.c
  gcc -o client1  client1.c
  gcc -o client2  client2.c

(Or just run: bash setup.sh)

=== EXECUTION ORDER ===
1. On jason-sdsu:     ./server
2. On volta-sdsu:     ./client1
3. On license-sdsu:   ./client2

=== ENVIRONMENT ===
Tested and working on:
  • Ubuntu 24.04 LTS
  • VirtualBox 7.x with Bridged Adapter networking
  • Three separate VMs with unique hostnames and IP addresses