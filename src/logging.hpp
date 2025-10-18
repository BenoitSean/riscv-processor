#include <iostream>
#include <fstream>
#include <execinfo.h>
#include <cpptrace/cpptrace.hpp>
#include <stdexcept>

#define ASSERT(condition, message) Logger::get_instance().assert(condition, message)
#define log_trace(message) Logger::get_instance().log(TraceP, message)
#define log_debug(message) Logger::get_instance().log(DebugP, message)
#define log_info(message) Logger::get_instance().log(InfoP, message)
#define log_warn(message) Logger::get_instance().log(WarnP, message)
#define log_error(message) Logger::get_instance().log(ErrorP, message)
#define log_fatal(message) Logger::get_instance().log(FatalP, message)

enum LogPriority{
    TraceP, DebugP, InfoP, WarnP, ErrorP, FatalP
};

class Logger{
    private: 
        LogPriority verbosity;
        const char* filepath;
        
    
    public:
        static Logger& get_instance() {
            static Logger instance;
            return instance;
        }

        void log(LogPriority priority, std::string message) {
            if (priority >= verbosity) {
                    std::ofstream FILE(filepath, std::ios_base::app);
                    switch (priority) {
                            case TraceP: FILE << "Trace:\t"; break;
                            case DebugP: FILE << "Debug:\t"; break;
                            case InfoP: FILE << "Info:\t"; break;
                            case WarnP: FILE << "Warn:\t"; break;
                            case ErrorP: FILE << "Error:\t"; break;
                            case FatalP: FILE << "Fatal:\t"; 
                            break;
                            }
                    if(priority != FatalP){
                        FILE << message << "\n";
                    }
                    else{
                        FILE << message <<" Trace: " << cpptrace::generate_trace() <<"\n";
                    }
                    FILE.close();
                    }
        }
        void assert(bool condition, std::string message){
            if(!condition){
                log(FatalP, message);
                throw std::runtime_error(message);
            }
        }
        void set_verbosity(LogPriority iVerbosity){
            verbosity = iVerbosity;
        }
        void set_output_file(const char* iFilepath){
            filepath = iFilepath;
        }
        Logger() {
            verbosity = TraceP;
            filepath = "out.log";
            std::ofstream FILE(filepath, std::ios_base::trunc);
            FILE.close();
        }

};