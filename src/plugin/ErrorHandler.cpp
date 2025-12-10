// ErrorHandler.cpp
// Implementation of error handling and logging system

#include "ErrorHandler.h"
#include <maya/MGlobal.h>
#include <maya/MTime.h>
#include <iostream>
#include <iomanip>
#include <sstream>
#include <ctime>

namespace LiquidMaya {

ErrorHandler& ErrorHandler::instance() {
    static ErrorHandler handler;
    return handler;
}

MStatus ErrorHandler::reportError(const MStatus& status,
                                  const MString& context,
                                  const char* function,
                                  const char* file,
                                  int line) {
    if (status == MStatus::kSuccess) {
        return MStatus::kSuccess;
    }

    ErrorHandler& handler = instance();

    std::string message = status.errorString().asChar();
    if (context.length() > 0) {
        message += " (Context: " + std::string(context.asChar()) + ")";
    }

    ErrorEntry entry(ErrorSeverity::Error, message,
                      function ? function : "",
                      file ? file : "",
                      line);

    handler.m_errors.push_back(entry);
    handler.logError(entry);

    // Also display in Maya if enabled
    if (handler.m_consoleEnabled) {
        MGlobal::displayError(MString(entry.message.c_str()));
    }

    return status;
}

MStatus ErrorHandler::reportWarning(const MString& message,
                                   const char* function,
                                   const char* file,
                                   int line) {
    ErrorHandler& handler = instance();

    ErrorEntry entry(ErrorSeverity::Warning, message.asChar(),
                      function ? function : "",
                      file ? file : "",
                      line);

    handler.m_errors.push_back(entry);
    handler.logError(entry);

    if (handler.m_consoleEnabled) {
        MGlobal::displayWarning(MString(entry.message.c_str()));
    }

    return MStatus::kSuccess;
}

MStatus ErrorHandler::reportInfo(const MString& message,
                                const char* function,
                                const char* file,
                                int line) {
    ErrorHandler& handler = instance();

    ErrorEntry entry(ErrorSeverity::Info, message.asChar(),
                      function ? function : "",
                      file ? file : "",
                      line);

    handler.m_errors.push_back(entry);
    handler.logError(entry);

    if (handler.m_consoleEnabled) {
        MGlobal::displayInfo(MString(entry.message.c_str()));
    }

    return MStatus::kSuccess;
}

MStatus ErrorHandler::reportDebug(const MString& message,
                                  const char* function,
                                  const char* file,
                                  int line) {
    ErrorHandler& handler = instance();

    if (handler.m_minSeverity > ErrorSeverity::Debug) {
        return MStatus::kSuccess;
    }

    ErrorEntry entry(ErrorSeverity::Debug, message.asChar(),
                      function ? function : "",
                      file ? file : "",
                      line);

    handler.m_errors.push_back(entry);
    handler.logError(entry);

    // Debug messages only go to log file
    return MStatus::kSuccess;
}

MStatus ErrorHandler::setLogFile(const MString& filePath) {
    m_logFilePath = filePath;

    if (m_logFile.is_open()) {
        m_logFile.close();
    }

    m_logFile.open(filePath.asChar(), std::ios::app);
    if (!m_logFile.is_open()) {
        return MStatus::kFailure;
    }

    // Write log header
    m_logFile << "\n===== LiquidMaya Log Session Started =====\n";
    m_logFile << "Time: " << getCurrentTime() << "\n\n";

    return MStatus::kSuccess;
}

MStatus ErrorHandler::enableConsoleOutput(bool enable) {
    m_consoleEnabled = enable;
    return MStatus::kSuccess;
}

MStatus ErrorHandler::enableFileOutput(bool enable) {
    m_fileEnabled = enable;
    if (!enable && m_logFile.is_open()) {
        m_logFile.close();
    }
    return MStatus::kSuccess;
}

MStatus ErrorHandler::setMinSeverity(ErrorSeverity severity) {
    m_minSeverity = severity;
    return MStatus::kSuccess;
}

bool ErrorHandler::hasErrors(ErrorSeverity severity) const {
    for (const auto& error : m_errors) {
        if (static_cast<int>(error.severity) >= static_cast<int>(severity)) {
            return true;
        }
    }
    return false;
}

MString ErrorHandler::getLastErrorMessage() const {
    if (m_errors.empty()) {
        return MString("No errors recorded");
    }

    // Find the last error with severity >= Error
    for (auto it = m_errors.rbegin(); it != m_errors.rend(); ++it) {
        if (it->severity >= ErrorSeverity::Error) {
            return MString(it->message.c_str());
        }
    }

    return MString("No errors recorded");
}

void ErrorHandler::clearErrors() {
    m_errors.clear();
}

MStatus ErrorHandler::checkMStatus(const MStatus& status,
                                   const MString& operation,
                                   bool showError) {
    if (status != MStatus::kSuccess && showError) {
        MString errorMsg = operation + " failed: " + status.errorString();
        return reportError(status, errorMsg);
    }
    return status;
}

void ErrorHandler::logError(const ErrorEntry& error) {
    if (!m_fileEnabled || !m_logFile.is_open()) {
        return;
    }

    // Skip if below minimum severity
    if (error.severity < m_minSeverity) {
        return;
    }

    m_logFile << formatErrorEntry(error) << std::endl;
    m_logFile.flush();
}

std::string ErrorHandler::severityToString(ErrorSeverity severity) const {
    switch (severity) {
        case ErrorSeverity::Debug:    return "DEBUG";
        case ErrorSeverity::Info:     return "INFO";
        case ErrorSeverity::Warning:  return "WARN";
        case ErrorSeverity::Error:    return "ERROR";
        case ErrorSeverity::Critical: return "CRITICAL";
        default:                      return "UNKNOWN";
    }
}

std::string ErrorHandler::formatErrorEntry(const ErrorEntry& error) const {
    std::ostringstream oss;
    oss << "[" << error.timestamp << "] "
        << std::setw(8) << std::left << severityToString(error.severity)
        << " " << error.message;

    if (!error.function.empty() || !error.file.empty() || error.line > 0) {
        oss << "\n  at ";
        if (!error.function.empty()) {
            oss << error.function << "()";
        }
        if (!error.file.empty()) {
            size_t pos = error.file.find_last_of("/\\");
            std::string filename = (pos != std::string::npos) ?
                                   error.file.substr(pos + 1) : error.file;
            oss << " (" << filename;
            if (error.line > 0) {
                oss << ":" << error.line;
            }
            oss << ")";
        }
    }

    return oss.str();
}

std::string ErrorHandler::getCurrentTime() const {
    time_t now = time(0);
    struct tm timeinfo;
    #ifdef _WIN32
    localtime_s(&timeinfo, &now);
    #else
    localtime_r(&now, &timeinfo);
    #endif

    char buffer[80];
    strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", &timeinfo);
    return std::string(buffer);
}

} // namespace LiquidMaya