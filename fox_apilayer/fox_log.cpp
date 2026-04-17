// fox_log.cpp - Logging implementation
#include "pch.h"
#include "fox_log.h"

namespace fox_layer {

    static std::mutex g_logMutex;
    static std::ofstream g_logFile;
    static bool g_initialized = false;
    static std::string g_layerName;

    static const char* LogLevelToString(LogLevel level) {
        switch (level) {
        case LogLevel::Debug:   return "DEBUG";
        case LogLevel::Info:    return "INFO";
        case LogLevel::Warning: return "WARN";
        case LogLevel::Error:   return "ERROR";
        default:                return "UNKNOWN";
        }
    }

    static std::string GetTimestamp() {
        SYSTEMTIME st;
        GetLocalTime(&st);
        char buf[64];
        snprintf(buf, sizeof(buf), "%04d-%02d-%02d %02d:%02d:%02d.%03d",
                 st.wYear, st.wMonth, st.wDay,
                 st.wHour, st.wMinute, st.wSecond, st.wMilliseconds);
        return buf;
    }

    void LogInit(const std::string& layerName) {
        std::lock_guard<std::mutex> lock(g_logMutex);
        if (g_initialized) return;

        g_layerName = layerName;

        // Create log directory under %LOCALAPPDATA%\fox_apilayer\logs
        char* localAppData = nullptr;
        size_t len = 0;
        if (_dupenv_s(&localAppData, &len, "LOCALAPPDATA") == 0 && localAppData) {
            std::filesystem::path logDir = std::filesystem::path(localAppData) / "fox_apilayer" / "logs";
            free(localAppData);

            std::error_code ec;
            std::filesystem::create_directories(logDir, ec);

            std::filesystem::path logPath = logDir / "fox_apilayer.log";
            g_logFile.open(logPath, std::ios::app);
        }

        g_initialized = true;

        if (g_logFile.is_open()) {
            g_logFile << "\n========================================\n";
            g_logFile << "[" << GetTimestamp() << "] " << layerName << " initialized\n";
            g_logFile << "========================================\n";
            g_logFile.flush();
        }
    }

    void LogShutdown() {
        std::lock_guard<std::mutex> lock(g_logMutex);
        if (!g_initialized) return;

        if (g_logFile.is_open()) {
            g_logFile << "[" << GetTimestamp() << "] " << g_layerName << " shutdown\n";
            g_logFile.close();
        }
        g_initialized = false;
    }

    void Log(LogLevel level, const char* fmt, ...) {
        std::lock_guard<std::mutex> lock(g_logMutex);
        if (!g_initialized || !g_logFile.is_open()) return;

        char buffer[2048];
        va_list args;
        va_start(args, fmt);
        vsnprintf(buffer, sizeof(buffer), fmt, args);
        va_end(args);

        g_logFile << "[" << GetTimestamp() << "][" << LogLevelToString(level) << "] " << buffer << "\n";
        g_logFile.flush();

        // Also output to debug console
        char debugBuf[2200];
        snprintf(debugBuf, sizeof(debugBuf), "[%s][%s] %s\n",
                 g_layerName.c_str(), LogLevelToString(level), buffer);
        OutputDebugStringA(debugBuf);
    }

} // namespace fox_layer
