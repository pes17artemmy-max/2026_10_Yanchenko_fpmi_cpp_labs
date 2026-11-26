#include <iostream>
#include <fstream>
#include <chrono>
#include <string>
std::time_t Now() {
    auto now = std::chrono::system_clock::now();
    return std::chrono::system_clock::to_time_t(now);
}

auto FormatTime(time_t time, bool is_utc_format) {
#if defined(_MSC_VER)
#pragma warning(push)
#pragma warning(disable: 4996)
#elif defined(__GNUC__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wdeprecated-declarations"
#endif

    return is_utc_format
        ? std::put_time(std::gmtime(&time), "%x %X")
        : std::put_time(std::localtime(&time), "%x %X");

#if defined(_MSC_VER)
#pragma warning(pop)
#elif defined(__GNUC__)
#pragma GCC diagnostic pop
#endif
}
bool IsEmailValid(std::string EmailAddress) {
    if (EmailAddress.empty() || EmailAddress.length() > 254) {
        return false;
    }
    int SymbolCount = 0;
    int SymbolIndex = -1;
    for (int i = 0; i < EmailAddress.length(); i++) {
        if(EmailAddress[i] == '@') {
            SymbolCount++;
            SymbolIndex = i;
        }
    }
    if (SymbolCount != 1) {
        return false;
    }
    std::string userName = EmailAddress.substr(0, SymbolIndex);
    std::string DomainName = EmailAddress.substr(SymbolIndex + 1);
    if (userName.empty()) {
        return false;
    }
    if (userName[0] == '.' || userName[userName.length() - 1] == '.') {
        return false;
    }
    if (userName.find("..") != std::string::npos) {
        return false;
    }
    for (int i = 0; i < userName.length(); i++) {
        char currentChar = userName[i];
        bool isLatinLetter = (currentChar >= 'a' && currentChar <= 'z') || (currentChar >= 'A' && currentChar <= 'Z');
        bool isDigit = (currentChar >= '0' && currentChar <= '9');
        if (!isLatinLetter && !isDigit && currentChar != '.' && currentChar != '_' && currentChar != '-') {
            return false;
        }
    }
    if(DomainName.empty()) {
        return false;
    }
    if(DomainName[0] == '.' || DomainName[DomainName.length() - 1] == '.') {
        return false;
    }
    if(DomainName.find('.') == std::string::npos){
        return false;
}
    std::string DomainPart = "";
    for (int i = 0; i < DomainName.length(); i++) {
        char currentChar = DomainName[i];
        if(currentChar == '.') {
            if(DomainPart.empty() || DomainPart[0] == '-' || DomainPart[DomainPart.length() - 1] == '-') {
                return false;
            }
            DomainPart = "";
        }
        else{
            bool isLatinLetter = (currentChar >= 'a' && currentChar <= 'z') || (currentChar >= 'A' && currentChar <= 'Z');
            if(!isLatinLetter){
                return false;
            }
            DomainPart += currentChar;
        }
    }
    if(DomainPart.empty() || DomainPart[0] == '-' || DomainPart[DomainPart.length() - 1] == '-') {
        return false;
    }
    return true;
}
int main() {
    std::ofstream logFile("log.txt");
    logFile.imbue(std::locale("ru_RU.UTF-8"));
    logFile << FormatTime(Now(), false) << " | opening file \"input.txt\"" << std::endl;
    std::ifstream inputFile("input.txt");
    if (!inputFile.is_open()) {
        logFile << FormatTime(Now(), false) << " | error opening file \"input.txt\"" << std::endl;
        return 1;
    }
    logFile << FormatTime(Now(), false) << " | file \"input.txt\" has been opened successfully" << std::endl;
    int validCount = 0;
    int invalidCount = 0;
    std::string validText = "";
    std::string invalidText = "";
    std::string currentLine;
    logFile << FormatTime(Now(), false) << " | reading lines from \"input.txt\"" << std::endl;
    while (getline(inputFile, currentLine)) {
        logFile << FormatTime(Now(), false) << " | got line: \"" << currentLine << "\"" << std::endl;
        logFile << FormatTime(Now(), false) << " | checking email" << std::endl;

        if (IsEmailValid(currentLine)) {
            logFile << FormatTime(Now(), false) << " | email is valid" << std::endl;
            validCount++;
            validText += currentLine + "\n";
        }
        else {
            logFile << FormatTime(Now(), false) << " | email is invalid" << std::endl;
            invalidCount++;
            invalidText += currentLine + "\n";
        }
    }
    inputFile.close();

    logFile << FormatTime(Now(), false) << " | opening file \"valid_emails.txt\"" << std::endl;
    std::ofstream validOutputFile("valid_emails.txt");
    logFile << FormatTime(Now(), false) << " | file \"valid_emails.txt\" has been opened successfully" << std::endl;
    logFile << FormatTime(Now(), false) << " | writing valid emails to \"valid_emails.txt\"" << std::endl;
    validOutputFile << validCount << std::endl;
    validOutputFile << validText;
    validOutputFile.close();

    logFile << FormatTime(Now(), false) << " | opening file \"invalid_emails.txt\"" << std::endl;
    std::ofstream invalidOutputFile("invalid_emails.txt");
    logFile << FormatTime(Now(), false) << " | file \"invalid_emails.txt\" has been opened successfully" << std::endl;
    logFile << FormatTime(Now(), false) << " | writing invalid emails to \"invalid_emails.txt\"" << std::endl;
    invalidOutputFile << invalidCount << std::endl;
    invalidOutputFile << invalidText;
    invalidOutputFile.close();

    logFile << FormatTime(Now(), false) << " | program has ended with code 0" << std::endl;
    logFile.close();




    return 0;
}