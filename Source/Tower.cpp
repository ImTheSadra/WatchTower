#include "WatchTower.h"
#include <fstream>

#define RESET   "\033[0m"
#define BLACK   "\033[30m"
#define RED     "\033[31m"
#define GREEN   "\033[32m"
#define YELLOW  "\033[33m"
#define BLUE    "\033[34m"
#define MAGENTA "\033[35m"
#define CYAN    "\033[36m"
#define WHITE   "\033[37m"

// Bright colors
#define BRIGHT_BLACK   "\033[90m"
#define BRIGHT_RED     "\033[91m"
#define BRIGHT_GREEN   "\033[92m"
#define BRIGHT_YELLOW  "\033[93m"
#define BRIGHT_BLUE    "\033[94m"
#define BRIGHT_MAGENTA "\033[95m"
#define BRIGHT_CYAN    "\033[96m"
#define BRIGHT_WHITE   "\033[97m"

// Background colors
#define BG_BLACK   "\033[40m"
#define BG_RED     "\033[41m"
#define BG_GREEN   "\033[42m"
#define BG_YELLOW  "\033[43m"
#define BG_BLUE    "\033[44m"
#define BG_MAGENTA "\033[45m"
#define BG_CYAN    "\033[46m"
#define BG_WHITE   "\033[47m"

// Styles
#define BOLD     "\033[1m"
#define DIM      "\033[2m"
#define ITALIC   "\033[3m"
#define UNDERLINE "\033[4m"

namespace WT{
    void WatchTower::Init(){
        
    }

    void WatchTower::Error(std::string content, bool logo){
        std::stringstream oss;

        size_t pos = 0;
        if (logo){
            while ((pos = content.find("\n", pos)) != std::string::npos) {
                content.replace(pos, 1, "\n\t");
                pos += 2;
            }
            oss << "[-]\t[" << id << "]\t" << content;
        } else {
            oss << "[==========Error==========]\n" << content << "\n[=========================]";
        }

        std::cerr << RED << oss.str() << "\n" << RESET;
        outputs.push_back({WatchTower::CmdOutput::Type::GotError, oss.str()});
    }

    void WatchTower::Warn(std::string content, bool logo){
        std::stringstream oss;

        if(logo){
            oss << "[!]\t[" << id << "]\t" << content;
        } else {
            oss << "[==========Warn===========]\n" << content << "\n[=========================]";
        }
        std::cout << YELLOW << oss.str() << "\n" << RESET;
        outputs.push_back({WatchTower::CmdOutput::Type::Warning, oss.str()});
    }

    void WatchTower::Log(std::string content, bool logo){
        std::stringstream oss;

        if (logo){
            oss << "[~]\t[" << id << "]\t" << content;
        } else {
            oss << "[" << id << "]\t" << content;
        }

        #ifdef _DEBUG
        std::cout << WHITE << oss.str() << "\n" << RESET;
        #endif

        outputs.push_back({WatchTower::CmdOutput::Type::Logging, oss.str()});
    }

    void WatchTower::Succeed(std::string content, bool logo){
        std::stringstream oss;

        if (logo){
            oss << "[+]\t[" << id << "]\t" << content;
        } else {
            oss << "[" << id << "]\t" << content;
        }

        #ifdef _DEBUG
        std::cout << GREEN << oss.str() << "\n" << RESET;
        #endif

        outputs.push_back({WatchTower::CmdOutput::Type::Success_, oss.str()});
    }

    WatchTower::~WatchTower(){
        #ifdef _DEBUG
        std::ofstream file("last.log");
        if (!file.is_open()) {
            std::cerr << "Failed to open file" << std::endl;
        }
        
        for (const auto& o : outputs) {
            file << o.content.c_str() << std::endl;
        }
        
        file.close();
        #endif
    }

    WatchTower& WatchTower::Get(const std::string& id) {

        static std::unordered_map<
            std::string,
            std::unique_ptr<WatchTower>
        > instances;

        static std::mutex mutex;

        std::lock_guard<std::mutex> lock(mutex);

        auto& instance = instances[id];

        if (!instance) {
            instance = std::unique_ptr<WatchTower>(
                new WatchTower(id)
            );
        }

        return *instance;
    }
};