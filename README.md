# NetChecker 🛡️

A lightweight C++ console utility for checking host/IP availability (`ping`) with built-in input validation, security logging, and protection against **Command Injection** and **Argument Injection**.

## Features
- **Interactive Menu:** Ping hosts, view security logs in the console, or exit cleanly
- **Safe Input (`getline` + `EOF`):** Handles spaces properly and exits safely on `EOF` (`Ctrl+Z`) without infinite loops
- **Strict Validation:**
  - Whitelist of allowed characters (`a-z`, `A-Z`, `0-9`, `.`, `-`)
  - Blocks leading/trailing `-` and `.` (prevents flag injection like `-t`)
  - Validates IPv4 format by octets (`0–255`, 4 parts) and hostname format
- **Security Logging:** Saves all allowed checks and blocked attempts to `security_log.txt`

## How to Compile & Run (Windows)
```bash
g++ netchecker.cpp -o netchecker.exe
.\netchecker.exe
