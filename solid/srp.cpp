#include <iostream>

// Single Responsibility Principle
// bad design 
class Report {
    void generate() {
        std::cout << "generating report\n";
    }
    void saveToFile() {
        std::cout << "saving to file\n";
    }
    void sendMail() {
        std::cout << "sending mail...\n";
    }
};

// good design

class ReportGenerator {
    void generate() {
        std::cout << "generating report\n";
    }
};

class ReportSaver {
    void saveToFile() {
        std::cout << "saving to file\n";
    }
};

class ReportSender {
    void sendMail() {
        std::cout << "sending mail...\n";
    }
};