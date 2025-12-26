// TRAAITT Compatibility Stub for easylogging++.h
// Minimal logging stubs for compilation

#pragma once

#include <string>
#include <iostream>

// Basic log macros
#define LOG(level) std::cout
#define VLOG(level) std::cout

// Log levels (no-op defines)
#define INFO
#define WARNING
#define ERROR
#define DEBUG
#define TRACE

// Initialize macro (no-op)
#define INITIALIZE_EASYLOGGINGPP

// Easylogging namespace stubs
namespace el {
    enum class ConfigurationType { ToFile, ToStandardOutput };

    class Configurations {
    public:
        void setGlobally(ConfigurationType type, const std::string &value) {}
    };

    class Loggers {
    public:
        static void reconfigureAllLoggers(const Configurations&) {}
        static void setDefaultConfigurations(const Configurations&, bool) {}
        static void addFlag(int) {}
    };

    namespace Level {
        enum Type { Global = 0, Trace = 1, Debug = 2, Fatal = 3, Error = 4, Warning = 5, Info = 6 };
    }
}

// Common macros
#define MLOG_SET_THREAD_NAME(name)
#define MWARNING(msg) std::cerr << "WARNING: " << msg << std::endl
#define MERROR(msg) std::cerr << "ERROR: " << msg << std::endl
#define MINFO(msg) std::cout << "INFO: " << msg << std::endl
#define MDEBUG(msg) std::cout << "DEBUG: " << msg << std::endl
