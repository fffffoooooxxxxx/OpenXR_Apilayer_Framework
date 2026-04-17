// fox_log.h - Logging utility for fox_apilayer
#pragma once

#include <string>
#include <cstdarg>

namespace fox_layer {

    // Log levels
    enum class LogLevel {
        Debug,
        Info,
        Warning,
        Error
    };

    // Initialize logging system
    void LogInit(const std::string& layerName);

    // Shutdown logging system
    void LogShutdown();

    // Log a message
    void Log(LogLevel level, const char* fmt, ...);

    // Convenience macros
    #define FOX_LOG_DEBUG(fmt, ...)   fox_layer::Log(fox_layer::LogLevel::Debug,   fmt, ##__VA_ARGS__)
    #define FOX_LOG_INFO(fmt, ...)    fox_layer::Log(fox_layer::LogLevel::Info,    fmt, ##__VA_ARGS__)
    #define FOX_LOG_WARNING(fmt, ...) fox_layer::Log(fox_layer::LogLevel::Warning, fmt, ##__VA_ARGS__)
    #define FOX_LOG_ERROR(fmt, ...)   fox_layer::Log(fox_layer::LogLevel::Error,   fmt, ##__VA_ARGS__)

} // namespace fox_layer
