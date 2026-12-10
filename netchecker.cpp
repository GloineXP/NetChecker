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
int main() {
    std::string target;

    std::cout << "=== NetChecker v0.4 (Secure) ===\n";

    while (true) {
    
    std::cout << "Enter IP or site (e.g. google.com or 8.8.8.8): ";
    std::cin >> target;

    if (target == "exit") {
        std::cout << "Shutting down...\n";
        break;
    }

    if(!isTargetSafe(target)) {
        std::cout << "[ALERT] Dangerout symbol detected! Blocked.\n";
        writeLog("[BLOCKED] Dangerous input: " + target);
    } else {
        writeLog("[OK] Pinged target: " + target);
    std::string command = "Ping -n 2 " + target;
    system(command.c_str());
    break;
    }
}   
    return 0;
}
