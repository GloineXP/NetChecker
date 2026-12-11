#include <iostream>
#include <string>
#include <cstdlib>
#include <fstream>
bool isTargetSafe(std::string target) {
    for (char c : target) {
        bool isLetter = (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
        bool isDigit = (c >= '0' && c <= '9');
        bool isSymbol = (c == '.' || c == '-');
        if (!isLetter && !isDigit && !isSymbol) {
            return false;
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
    char choice;
    std::string target;

    std::cout << "=== NetChecker v0.5 (Menu + Logs) ===\n";

    while (true) {
        std::cout << "\n1. Ping host / IP\n";
        std::cout << "2/ View security logs\n";
        std::cout << "3/ Exit\n";
        std::cout << "Choose option (1-3): ";
        std::cin >> choice;
        switch (choice) {
        case '1':
            std::cout << "Enter Ip or site (e.g. google.com or 8.8.8.8): ";
            std::cin >> target;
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
