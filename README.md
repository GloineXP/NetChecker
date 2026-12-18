# NetChecker v1.0 🛡️

A lightweight C++ console utility for network diagnostics (`ping` + TCP port scanner) with strict input validation, timestamped security logging, and protection against **Command Injection** and **Argument Injection**.

## Features
- **Interactive Menu:** Ping hosts, scan common TCP ports, view security logs, or exit cleanly
- **TCP Port Scanner (Winsock2):** Checks common ports (`21`, `22`, `80`, `443`, `3389`) using non-blocking sockets with a 1-second timeout
- **Safe Input (`getline` + `EOF`):** Handles spaces properly and exits safely on `EOF` (`Ctrl+Z`) without infinite loops
- **Strict Validation:**
  - Whitelist of allowed characters (`a-z`, `A-Z`, `0-9`, `.`, `-`)
  - Blocks leading/trailing `-` and `.` (prevents flag injection like `-t`)
  - Validates IPv4 format by octets (`0–255`, 4 parts) and hostname format
- **Timestamped Security Logging:** Saves all checks, open ports, and blocked attempts with date & time to `security_log.txt`

## How to Compile & Run (Windows)
```bash
g++ netchecker.cpp -o netchecker.exe -lws2_32
.\netchecker.exe
