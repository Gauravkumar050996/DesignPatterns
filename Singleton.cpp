#include <iostream>
#include <string>

// Singleton Pattern: ensures exactly one object exists and provides a global
// access point to it.

class Logger {
public:
    // Returns the one and only Logger object.
    static Logger& getInstance() {
        static Logger instance;
        return instance;
    }

    void log(const std::string& message) const {
        std::cout << "Log: " << message << '\n';
    }

    Logger(const Logger&) = delete;
    Logger& operator=(const Logger&) = delete;
    Logger(Logger&&) = delete;
    Logger& operator=(Logger&&) = delete;

private:
    Logger() = default;
};

int main() {
    Logger& firstLogger = Logger::getInstance();
    Logger& secondLogger = Logger::getInstance();

    firstLogger.log("Application started");

    std::cout << "Both references point to the same object: "
              << (&firstLogger == &secondLogger ? "true" : "false") << '\n';

    return 0;
}
