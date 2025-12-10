// ErrorHandler.h
// Centralized error handling and logging system

#pragma once

#include <maya/MStatus.h>
#include <maya/MString.h>
#include <string>
#include <vector>
#include <fstream>

namespace LiquidMaya {

// Error severity levels
enum class ErrorSeverity {
    Debug,
    Info,
    Warning,
    Error,
    Critical
};

// Error entry structure
struct ErrorEntry {
    ErrorSeverity severity;
    std::string message;
    std::string function;
    std::string file;
    int line;
    std::string timestamp;

    ErrorEntry(ErrorSeverity sev, const std::string& msg,
               const std::string& func, const std::string& f, int l)
        : severity(sev), message(msg), function(func), file(f), line(l) {

        // Get current timestamp
        time_t now = time(0);
        struct tm timeinfo;
        #ifdef _WIN32
        localtime_s(&timeinfo, &now);
        #else
        localtime_r(&now, &timeinfo);
        #endif

        char buffer[80];
        strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", &timeinfo);
        timestamp = buffer;
    }
};

// Error handler class
class ErrorHandler {
public:
    // Singleton access
    static ErrorHandler& instance();

    // Error reporting functions
    static MStatus reportError(const MStatus& status,
                                const MString& context = "",
                                const char* function = nullptr,
                                const char* file = nullptr,
                                int line = 0);

    static MStatus reportWarning(const MString& message,
                                  const char* function = nullptr,
                                  const char* file = nullptr,
                                  int line = 0);

    static MStatus reportInfo(const MString& message,
                               const char* function = nullptr,
                               const char* file = nullptr,
                               int line = 0);

    static MStatus reportDebug(const MString& message,
                               const char* function = nullptr,
                               const char* file = nullptr,
                               int line = 0);

    // Error management
    MStatus setLogFile(const MString& filePath);
    MStatus enableConsoleOutput(bool enable);
    MStatus enableFileOutput(bool enable);
    MStatus setMinSeverity(ErrorSeverity severity);

    // Error retrieval
    const std::vector<ErrorEntry>& getErrors() const { return m_errors; }
    bool hasErrors(ErrorSeverity severity = ErrorSeverity::Error) const;
    MString getLastErrorMessage() const;
    void clearErrors();

    // Maya integration
    MStatus checkMStatus(const MStatus& status,
                        const MString& operation,
                        bool showError = true);

    // Utility macros (to be defined in .cpp)
    #define LIQUID_MAYA_ERROR_CHECK(status, operation) \
        ErrorHandler::instance().checkMStatus(status, operation)

    #define LIQUID_MAYA_REPORT_ERROR(message) \
        ErrorHandler::reportError(MStatus::kFailure, message, __FUNCTION__, __FILE__, __LINE__)

    #define LIQUID_MAYA_REPORT_WARNING(message) \
        ErrorHandler::reportWarning(message, __FUNCTION__, __FILE__, __LINE__)

    #define LIQUID_MAYA_REPORT_INFO(message) \
        ErrorHandler::reportInfo(message, __FUNCTION__, __FILE__, __LINE__)

private:
    ErrorHandler() = default;
    ~ErrorHandler() = default;
    ErrorHandler(const ErrorHandler&) = delete;
    ErrorHandler& operator=(const ErrorHandler&) = delete;

    // Internal logging
    void logError(const ErrorEntry& error);
    std::string severityToString(ErrorSeverity severity) const;
    std::string formatErrorEntry(const ErrorEntry& error) const;

    // State
    std::vector<ErrorEntry> m_errors;
    std::ofstream m_logFile;
    MString m_logFilePath;
    bool m_consoleEnabled;
    bool m_fileEnabled;
    ErrorSeverity m_minSeverity;
};

// Convenience functions
namespace Error {
    inline MStatus report(const MStatus& status, const MString& context) {
        return ErrorHandler::reportError(status, context);
    }

    inline MStatus warning(const MString& message) {
        return ErrorHandler::reportWarning(message);
    }

    inline MStatus info(const MString& message) {
        return ErrorHandler::reportInfo(message);
    }
}

} // namespace LiquidMaya

// Convenience macros for use throughout the codebase
#define LIQUID_CHECK(status) \
    LiquidMaya::ErrorHandler::instance().checkMStatus(status, "Operation", true)

#define LIQUID_WARN(message) \
    LiquidMaya::ErrorHandler::reportWarning(message, __FUNCTION__, __FILE__, __LINE__)

#define LIQUID_INFO(message) \
    LiquidMaya::ErrorHandler::reportInfo(message, __FUNCTION__, __FILE__, __LINE__)

#define LIQUID_DEBUG(message) \
    LiquidMaya::ErrorHandler::reportDebug(message, __FUNCTION__, __FILE__, __LINE__)

#define LIQUID_FAIL(message) \
    LiquidMaya::ErrorHandler::reportError(MStatus::kFailure, message, __FUNCTION__, __FILE__, __LINE__)