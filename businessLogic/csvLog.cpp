#include <ctime>
#include <iomanip>
#include <sstream>
#include "csvLog.h"

namespace {
std::string formatTime(const char* format) {
    std::time_t now = std::time(nullptr);
    std::tm local{};
#ifdef _WIN32
    localtime_s(&local, &now);
#else
    localtime_r(&now, &local);
#endif
    std::ostringstream ss;
    ss << std::put_time(&local, format);
    return ss.str();
}
}

csvLog::~csvLog() {
    logFile.close();
}
csvLog::csvLog() {
    logFile.open("logs_" + formatTime("%Y%m%d_%H%M%S") + ".csv");
}

std::string csvLog::getCurrentTime() {
    return formatTime("%Y-%m-%d %H:%M:%S");
}
void csvLog::logEvent(char str) {

    if (logFile.is_open()) {
        logFile << "Cartridge "
                << str
                << ", "
                << getCurrentTime()
                << std::endl;
    }
}