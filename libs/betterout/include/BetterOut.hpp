//BetterOut.hpp

/*

    BetterOut is a lightweight, header-only library that logs output and add color support, type managing and more.
    
    BetterOut licensed under MIT licence, so feel free to use.

    2025-07-08

*/

#include <ctime>
#include <iostream>
#include <string>
#include <filesystem>
#include <fstream>
#include <chrono>
#include <algorithm>
#include <sstream>
#include <unordered_map>
#include <iomanip>

class BetterOut {

public:

    enum class Color {
        Reset = 0,
        Black = 30,
        Red = 31,
        Green = 32,
        Yellow = 33,
        Blue = 34,
        Magenta = 35,
        Cyan = 36,
        White = 37,

        BrightBlack = 90,
        BrightRed = 91,
        BrightGreen = 92,
        BrightYellow = 93,
        BrightBlue = 94,
        BrightMagenta = 95,
        BrightCyan = 96,
        BrightWhite = 97,
    };

    enum class OutputType{
        Error = 1,
        Warning = 2,
        Info = 3,
        Output = 4,
        ImportantOutput = 5
    };

    enum class ThemeKey { Error, Warning, Info, Default, ImportantOutput };

    BetterOut(bool enableLogging){
        if(enableLogging) {
            std::cerr << "Please enter a path for log files! Logging will not be enabled." << std::endl;
            this->isLoggingEnabled = false;
            //because library has no default-path.
            
        }else {
            this->isLoggingEnabled = false;
        }

    }

    BetterOut(bool enableLogging, const std::string& path){
        if(enableLogging) {
            this->isLoggingEnabled = true;
            this->path = path;
            this->currentLogFile = (std::filesystem::path(path) / "log").string();
            addTimestamp(this->currentLogFile);
            this->currentLogFile += ".txt";

            if(!checkPath(path)) {
                createLogDir(path);
            }
            createLogFile(currentLogFile);
            
        }else {
            std::cout << "Not enabled logging but still entered path. Please enable logging if you want to log output." << std::endl;
            BetterOut::isLoggingEnabled = false;
        }

    }
    ~BetterOut() = default;

    void log(BetterOut::OutputType outputType, const std::string& str, bool endLine = true){
        if(isLoggingEnabled) {
            auto now = std::chrono::system_clock::now();
            std::time_t now_time_t = std::chrono::system_clock::to_time_t(now);
            Log log{outputType, str, now_time_t};
            
            addLog(log);
        }

        output(outputType, str, endLine);
        
    }

    void logRaw(OutputType outputType, const std::string& str) {
        if (isLoggingEnabled) {
            auto now = std::chrono::system_clock::now();
            std::time_t now_time_t = std::chrono::system_clock::to_time_t(now);
            Log log{outputType, str, now_time_t};
            addLog(log);
        }
    }


    void out(bool isImportant, const std::string& str, bool endLine = true) {
        out(isImportant, str, endLine, defaultColor);
    }
    void out(bool isImportant, const std::string& str, bool endLine, Color color) {
        if(isImportant) {
            if(isLoggingEnabled) {
                auto now = std::chrono::system_clock::now();
                std::time_t now_time_t = std::chrono::system_clock::to_time_t(now);
                Log log{OutputType::ImportantOutput, str, now_time_t};
                
                addLog(log);
            }
            output(OutputType::ImportantOutput, str, endLine, color);
        }else {
            if(isLoggingEnabled) {
                auto now = std::chrono::system_clock::now();
                std::time_t now_time_t = std::chrono::system_clock::to_time_t(now);
                Log log{OutputType::Output, str, now_time_t};
                
                addLog(log);
            }
            output(OutputType::Output, str, endLine, color);
        }
    }

    void changeLogPath(const std::string newPath){
        this->path = newPath;
        this->currentLogFile = this-> path + "/log";
        addTimestamp(this->currentLogFile);
        this->currentLogFile += ".txt";

        if(!checkPath(path)) {
            createLogDir(path);
        }

    }

    void setTheme(std::unordered_map<ThemeKey, Color> colorMap) {
        if(colorMap.count(ThemeKey::Error)) {
            this->ErrorColor = colorMap[ThemeKey::Error];
        }
        if(colorMap.count(ThemeKey::Warning)) {
            this->WarningColor = colorMap[ThemeKey::Warning];
        }
        if(colorMap.count(ThemeKey::Info)) {
            this->InfoColor = colorMap[ThemeKey::Info];
        }
        if(colorMap.count(ThemeKey::Default)) {
            this->defaultColor = colorMap[ThemeKey::Default];
        }
        if(colorMap.count(ThemeKey::ImportantOutput)) {
            this->ImportantOutputColor = colorMap[ThemeKey::ImportantOutput];
        }
    }

    void setColor(const Color& color) {
        this->defaultColor = color;
    }

    void enableLogging() {
        this->isLoggingEnabled = true;
    }
    void disableLogging() {
        this->isLoggingEnabled = false;
    }
    void restartLogging() {
        this->currentLogFile = this-> path + "/log";
        addTimestamp(this->currentLogFile);
        this->currentLogFile += ".txt";
    }


    std::string getCurrentLogFile() {
        return currentLogFile;
    }

    std::string getLogPath() {
        return path;
    }

    void clearLog() {
        std::ofstream ofs(currentLogFile, std::ofstream::out | std::ofstream::trunc);
        ofs.close();
    }

    bool isLogging() const {
        return isLoggingEnabled;
    }

    void enableColors() {
        this->isColorsEnabled = true;
    }
    void disableColors() {
        this->isColorsEnabled = false;
    }


private:

    bool isLoggingEnabled;
    bool isColorsEnabled = false;

    std::string path;
    std::string currentLogFile;

    Color defaultColor = Color::White;

    Color ErrorColor = Color::Red;
    Color WarningColor = Color::Yellow;
    Color InfoColor = Color::BrightCyan;
    Color ImportantOutputColor = Color::BrightMagenta;

    struct Log {
        OutputType type;
        std::string message;
        std::time_t timestamp;
    };

    void output(OutputType outputType, const std::string& str, bool endLine) {
        output(outputType, str, endLine, defaultColor);
    }

    void output(OutputType outputType, const std::string& str, bool endLine, Color color) {
        switch(outputType) {
            case OutputType::Error:
                if(isColorsEnabled)
                    printError(str, ErrorColor, endLine);
                else
                    printErrorRaw(str, endLine);
                break;
            case OutputType::Warning:
                if(isColorsEnabled)
                    printOther(str, WarningColor, endLine);
                else
                    printOtherRaw(str, endLine);
                break;
            case OutputType::Info:
                if(isColorsEnabled)
                    printOther(str, InfoColor, endLine);
                else
                    printOtherRaw(str, endLine);
                break;
            case OutputType::Output:
                if(isColorsEnabled)
                    printOther(str, color, endLine);
                else
                    printOtherRaw(str, endLine);
                break;
            case OutputType::ImportantOutput:
                if(isColorsEnabled)
                    printOther(str, ImportantOutputColor, endLine);
                else
                    printOtherRaw(str, endLine);
                break;
            }
    }

    void printOther(const std::string& str, Color color, bool endLine=true) {
        std::string colorCode = "\033[" + std::to_string(static_cast<int>(color)) + "m";
        std::string resetCode = "\033[" + std::to_string(static_cast<int>(Color::Reset)) + "m";
        std::cout << colorCode << str << resetCode;
        if (endLine) std::cout << std::endl;
    }
    void printOtherRaw(const std::string& str, bool endLine=true) {
        std::cout << str;
        if (endLine) std::cout << std::endl;
    }
    void printError(const std::string& str, Color color, bool endLine=true) {
        std::string colorCode = "\033[" + std::to_string(static_cast<int>(color)) + "m";
        std::string resetCode = "\033[" + std::to_string(static_cast<int>(Color::Reset)) + "m";
        std::cerr << colorCode << str << resetCode;
        if (endLine) std::cerr << std::endl;
    }
    void printErrorRaw(const std::string& str, bool endLine=true) {
        std::cerr << str;
        if (endLine) std::cerr << std::endl;
    }


    void addLog(const Log& log) {
        std::string outputType;
        std::string message;
        std::string timestamp;

        switch (log.type) {

            case OutputType::Error:
                outputType = "Error";
                break;
            case OutputType::Warning:
                outputType = "Warning";
                break;
            case OutputType::Info:
                outputType = "Info";
                break;
            case OutputType::Output:
                outputType = "Output";
                break;
            case OutputType::ImportantOutput:
                outputType = "ImportantOutput";
                break;
            default:
                outputType = "Type" + std::to_string(static_cast<int>(log.type));
        }

        message = log.message;
        timestamp = std::string(std::ctime(&log.timestamp));
        timestamp.erase(std::remove(timestamp.begin(), timestamp.end(), '\n'), timestamp.end());

        writeLogToFile(outputType, message, timestamp);
    }


    void addTimestamp(std::string& filename) {
        auto now = std::chrono::system_clock::now();
        auto now_time_t = std::chrono::system_clock::to_time_t(now);
        
        std::tm now_tm = *std::localtime(&now_time_t);
        
        std::ostringstream oss;
        oss << std::put_time(&now_tm, "%Y%m%d_%H%M%S");
        
        filename += "_" + oss.str();
    }

    //file operations

    bool checkPath(const std::string& path) {
        return std::filesystem::exists(std::filesystem::path(path));
    }

    bool createLogDir(const std::string& path) {
        return std::filesystem::create_directories(path);
    }
    void createLogFile(const std::string& filePath) {
        std::ofstream(filePath).close();
    }

    bool writeLogToFile(const std::string& outputType, const std::string& message, const std::string& timestamp) {

        std::string log;
        log = "(" + outputType + ")" + "(" + timestamp + ")" + " " + "\"" + message + "\"" + "\n";
        
        try {
            std::ofstream LogFile(currentLogFile, std::ios::app);
            
            if(LogFile.is_open()) {
                LogFile << log;
                LogFile.close();
            }else {
                std::cerr << "Something went wrong while writing logs." << std::endl;
            }

        }catch(...) {
            return false;
        }

        return true;
    }

};