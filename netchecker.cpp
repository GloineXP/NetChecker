#include <iostream>
#include <string>
#include <cstdlib>
#include <fstream>
#include <ctime>
#include <winsock2.h>
#include <ws2tcpip.h>
void writeLog(std::string message);
bool isPortOpen(std::string host, int port) {
    struct addrinfo hints = {};
    hints.ai_family = AF_INET;
    hints.ai_socktype = SOCK_STREAM;
    struct addrinfo* result = nullptr;
    std::string portStr = std::to_string(port);
    if (getaddrinfo(host.c_str(), portStr.c_str(), &hints, &result) != 0) {
        return false;
    }
    SOCKET sock = socket(result->ai_family, result->ai_socktype, result->ai_protocol);
    if (sock == INVALID_SOCKET) {
        freeaddrinfo(result);
        return false;
    }
    u_long mode = 1;
    ioctlsocket(sock, FIONBIO, &mode);
    connect(sock, result->ai_addr, (int)result->ai_addrlen);
    fd_set writeSet;
    FD_ZERO(&writeSet);
    FD_SET(sock, &writeSet);
    timeval timeout;
    timeout.tv_sec = 1;
    timeout.tv_usec = 0;
    bool isOpen = false;
    if (select(0, nullptr, &writeSet, nullptr, &timeout) > 0) {
        int so_error = 0;
        int len = sizeof(so_error);
        getsockopt(sock, SOL_SOCKET, SO_ERROR, (char*)&so_error, &len);
        if (so_error == 0) {
            isOpen = true;
        }
    }
    closesocket(sock);
    freeaddrinfo(result);
    return isOpen;
}
void scanPorts(std::string target) {
    WSADATA wsaData;
    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {
        std::cout << "[ERROR] Failed to initialize Winsock.\n";
        return;
    }
        int ports[] = { 21, 22, 80, 443, 3389};
        std::cout << "\nScanning common ports on " << target << "...\n";
        for (int port : ports) {
            if (isPortOpen(target, port)) {
                std::cout << " Port " << port << " -> [OPEN]\n";
                writeLog("[SCAN] " + target + " port " + std::to_string(port) + " OPEN");
            } else {
                std::cout << " Port " << port << " -> [CLOSED]\n";
            }
        }
        WSACleanup();
}
bool isValidIPv4(std::string s) {
    int dots = 0;
    int num = 0;
    int digits = 0;
    for (char c : s) {
        if (c == '.') {
            if (digits == 0) return false;
            dots++;
            num = 0;
            digits = 0;
        } else if (c >= '0' && c <= '9') {
            num = num * 10 + (c - '0');
            digits++;
            if (digits > 3 || num > 255) return false;
        } else {
            return false;
        }
        }
        return (dots == 3 && digits > 0);
}
bool isTargetSafe(std::string target) {
    if (target.empty()) return false;
    if (target.front() == '-' || target.front() == '.') return false;
    if (target.back() == 'n' || target.back() == 'n') return false;
    bool hasLetter = false; 
    for (char c : target) {
        bool isLetter = (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
        bool isDigit = (c >= '0' && c <= '9');
        bool isSymbol = (c == '.' || c == '-');
        if (isLetter) hasLetter = true;
        if (!isLetter && !isDigit && !isSymbol) {
            return false;
        }
        if (target.find("..") != std::string::npos) return false;
        if (!hasLetter) {
            return isValidIPv4(target);
        }
    }
    return true;
}
std::string getCurrenttime() {
    std::time_t now = std::time(nullptr);
    std::tm* localTime = std::localtime(&now);
    char buffer[20];
    std::strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", localTime);
    return std::string(buffer);
}
void writeLog(std::string message) {
    std::ofstream logFile("security_log.txt", std::ios::app);
    if (logFile.is_open()) {
        logFile << "[" << getCurrenttime() << "] " << message << "\n";
        logFile.close();
    }
}
void readLogs() {
    std::ifstream logFile("security_log.txt");
    if (!logFile.is_open()) {
        std::cout << "Log file is empty or not created yet.\n";
        return;
    }
    std::cout << "\n--- SECURITY LOGS ---\n";
    std::string line;
    while (std::getline(logFile, line)) {
        std::cout << line << "\n";
    }
    std::cout << "-------------------------\n";
    logFile.close();
}
    
int main() {
    std::string choiceLine;
    std::string target;

    std::cout << "=== NetChecker v1.0 (Ping + Port Scanner + Logs) ===\n";

    while (true) {
        std::cout << "\n1. Ping host / IP\n";
        std::cout << "2. Scan common ports\n";
        std::cout << "3. View security logs\n";
        std::cout << "4. Exit\n";
        std::cout << "Choose option (1-4): ";
        if (!std::getline(std::cin, choiceLine)) {
            std::cout << "\n[INFO] Input closed (EOF). Shutting down...\n";
            break;
        }
        char choice = '?';
        if (choiceLine.size() == 1) {
            choice = choiceLine[0];
        }
        switch (choice) {
        case '1':
            std::cout << "Enter Ip or site (e.g. google.com or 8.8.8.8): ";
            if (!std::getline(std::cin, target)) {
                std::cout << "\n[INFO] Input closed (EOF). Shutting down...\n";
                return 0;
            }
            if (!isTargetSafe(target)) {
                std::cout << "[ALERT] Dangerous symbol detected! Blocked.\n";
                writeLog("[BLOCKED] Attempted to ping unsafe target: " + target);
                break;
            } else {
            writeLog("[OK] Pinged target: " + target);
            std::string command = "ping -n 2 " + target;
            system(command.c_str());
        }
        break;
        case '2':
        std::cout<< "Enter IP or site to scan: ";
    if(!std::getline(std::cin, target)) {
        std::cout << "\n[INFO] Inputclosed (EOF). Shutting down...\n";
        return 0;
    }
    if(!isTargetSafe(target)) {
        std::cout << "[ALERT] Invalid target format! Blocked.\n";
        writeLog("[BLOCKED] Unsafe scan target: " + target);
    } else {
        scanPorts(target);
    }
    break;
        case '3':
           readLogs();
           break;

        case '4':
           std::cout << "Shutting down...\n";
           return 0;


           default:
           std::cout << "Invalid choice! please enter 1, 2, 3 or 4.\n";
           break;
    }
}
return 0;
}
