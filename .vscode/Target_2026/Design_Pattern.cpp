//Logger class of Singleton:---Logger Singleton using ofstream / ifstream
#include <iostream>
#include <fstream>
#include <string>
#include <mutex>
using namespace std;

class Logger {
private:
    ofstream outFile;
    static mutex m;

    // Private constructor
    Logger() {
        outFile.open("log.txt", ios::app);  // append mode
        if (!outFile.is_open()) {
            throw runtime_error("Unable to open log file");
        }
    }

    // Disable copy
    Logger(const Logger&) = delete;
    Logger& operator=(const Logger&) = delete;

public:
    // Singleton access
    static Logger& getInstance() {
        static Logger instance;   // thread-safe in C++11+
        return instance;
    }

    // Log message
    void log(const string& message) {
        lock_guard<mutex> lock(m);
        outFile << message << endl;
    }

    // Read log file
    static void readLogs() {
        ifstream inFile("log.txt");
        string line;

        while (getline(inFile, line)) {
            cout << line << endl;
        }
    }

    // Destructor
    ~Logger() {
        if (outFile.is_open()) {
            outFile.close();
        }
    }
};

// Static mutex definition
mutex Logger::m;


