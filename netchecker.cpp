#include <iostream>
#include <string>
#include <cstdlib>
#include <fstream>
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
void writeLog(std::string message) {
    std::ofstream logFile("security_log.txt", std::ios::app);
    if (logFile.is_open()) {
        logFile << message << "\n";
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

    std::cout << "=== NetChecker v0.6 (Safe Input) ===\n";

    while (true) {
        std::cout << "\n1. Ping host / IP\n";
        std::cout << "2/ View security logs\n";
        std::cout << "3/ Exit\n";
        std::cout << "Choose option (1-3): ";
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
           readLogs();
           break;

        case '3':
           std::cout << "Shutting down...\n";
           return 0;


           default:
           std::cout << "Invalid choice! please enter 1, 2 or 3.\n";
           break;
    }
}
return 0;
}
