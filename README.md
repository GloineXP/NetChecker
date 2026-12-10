# NetChecker 🛡️

A lightweight C++ console utility for checking host/IP availability (`ping`) with built-in protection against **Command Injection**.

## Features
- Whitelist input validation (allows only English letters, digits, `.` and `-`)
- Blocks dangerous shell symbols (`&`, `|`, `;`, `$`, etc.)
- Clean exit with `exit` command or automatically after a successful check

## How to Compile & Run (Windows)
```bash
g++ netchecker.cpp -o netchecker.exe
.\netchecker.exe
