#include<iostream>
#include<string>

using namespace std;

//chain of Responsibility Pattern is a behavioral design pattern that allows passing
//request along the chain of potential handlers until one of them handles the request.

class Logprocessor {
public:
    int logLevel;
    static const int INFO = 1;
    static const int DEBUG = 2;
    static const int ERROR = 3;
    static const int FATAL = 4;
    
    Logprocessor* next;
    virtual void setNext(Logprocessor* next) {
        this->next = next;
    }
    virtual void processRequest(int level, const string& request) {
        if (logLevel == level) {
            cout <<"LogLevel: " << logLevel << " LogProcessor: " << request << endl;
            WriteLog(request);
        }
        if (next) {
            next->processRequest(level, request);
        }
    }
    virtual void WriteLog(const string& request)  = 0;
    virtual ~Logprocessor() = default;

};

class DebugLogProcessor : public Logprocessor {
public:
    DebugLogProcessor(int level) {
        logLevel = level;
    }
    void WriteLog(const string& request) override {
        cout << "DebugLogProcessor: " << request << endl;
    }
};  


class ErrorLogProcessor : public Logprocessor {
public:
    ErrorLogProcessor(int level) {

      logLevel = level;

    }
    void WriteLog(const string& request) override {
        cout << "ErrorLogProcessor: " << request << endl;
    }
};  

class FatalLogProcessor : public Logprocessor {
public:
    FatalLogProcessor(int level) {
        logLevel = level;
    }
    void WriteLog(const string& request) override {
        cout << "FatalLogProcessor: " << request << endl;
    }
};  

class InfoLogProcessor : public Logprocessor {
public:
    InfoLogProcessor(int level){
         logLevel = level;
    }
    void WriteLog(const string& request) override {
        cout << "InfoLogProcessor: " << request << endl;
    }
};  


Logprocessor* getLogProcessor() {
    Logprocessor* infoProcessor = new InfoLogProcessor(Logprocessor::INFO);
    Logprocessor* debugProcessor = new DebugLogProcessor(Logprocessor::DEBUG);
    Logprocessor* errorProcessor = new ErrorLogProcessor(Logprocessor::ERROR);
    Logprocessor* fatalProcessor = new FatalLogProcessor(Logprocessor::FATAL);

    infoProcessor->setNext(debugProcessor);
    debugProcessor->setNext(errorProcessor);
    errorProcessor->setNext(fatalProcessor);

    return infoProcessor;
}

int main() {
    cout << "Chain of Responsibility Pattern Example" << endl;
    Logprocessor* LogProcessor = getLogProcessor();
    cout << "Logging Messages" << endl;
    cout<<"Info Log: "<<endl;
    LogProcessor->processRequest(Logprocessor::INFO, "This is an info message.");
     cout<<"Debug Log: "<<endl;
    LogProcessor->processRequest(Logprocessor::DEBUG, "This is a debug message.");
    cout<<"Error Log: "<<endl;
    LogProcessor->processRequest(Logprocessor::ERROR, "This is an error message.");
    cout<<"Fatal Log: "<<endl;
    LogProcessor->processRequest(Logprocessor::FATAL, "This is a fatal message.");
    return 0;
}