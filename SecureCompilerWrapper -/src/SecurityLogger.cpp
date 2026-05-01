#include "../include/SecurityLogger.h"
#include <sstream>
#include <iomanip>

// ============================================================
//  Singleton getInstance()
//  İlk çağrıda nesne oluşturulur, sonraki çağrılarda
//  aynı nesne döner. static local variable ile C++11'den
//  itibaren thread-safe çalışır.
// ============================================================
SecurityLogger& SecurityLogger::getInstance() {
    static SecurityLogger instance;
    return instance;
}

// ============================================================
//  Ana log metodu — diğerleri bunu çağırır
// ============================================================
void SecurityLogger::log(LogLevel level,
                         const std::string& source,
                         const std::string& message)
{
    LogEntry entry;
    entry.timestamp = getCurrentTime();
    entry.level     = level;
    entry.source    = source;
    entry.message   = message;
    entries.push_back(entry);
}

void SecurityLogger::info(const std::string& source, const std::string& msg) {
    log(LogLevel::INFO, source, msg);
}

void SecurityLogger::warning(const std::string& source, const std::string& msg) {
    log(LogLevel::WARNING, source, msg);
}

void SecurityLogger::critical(const std::string& source, const std::string& msg) {
    log(LogLevel::CRITICAL, source, msg);
}

// ============================================================
//  Rapor — tüm kayıtları formatlanmış string olarak döner
// ============================================================
std::string SecurityLogger::getFullReport() const {
    if (entries.empty())
        return "[SecurityLogger] Hic log kaydi yok.\n";

    std::string report = "===== GUVENLIK LOGU =====\n";
    for (const auto& e : entries) {
        report += "[" + e.timestamp + "] ";
        report += levelToString(e.level) + " ";
        report += "(" + e.source + ") ";
        report += e.message + "\n";
    }
    report += "=========================\n";
    report += "Toplam kayit: " + std::to_string(entries.size()) + "\n";
    report += "Kritik sayisi: " + std::to_string(getCriticalCount()) + "\n";
    return report;
}

int SecurityLogger::getEntryCount() const {
    return static_cast<int>(entries.size());
}

int SecurityLogger::getCriticalCount() const {
    int count = 0;
    for (const auto& e : entries)
        if (e.level == LogLevel::CRITICAL) count++;
    return count;
}

void SecurityLogger::clear() {
    entries.clear();
}

// ============================================================
//  PRIVATE yardımcılar
// ============================================================
std::string SecurityLogger::getCurrentTime() const {
    std::time_t now = std::time(nullptr);
    std::tm* t = std::localtime(&now);
    std::ostringstream ss;
    ss << std::setfill('0')
       << std::setw(2) << t->tm_hour << ":"
       << std::setw(2) << t->tm_min  << ":"
       << std::setw(2) << t->tm_sec;
    return ss.str();
}

std::string SecurityLogger::levelToString(LogLevel level) const {
    switch (level) {
        case LogLevel::INFO:     return "[INFO]    ";
        case LogLevel::WARNING:  return "[WARNING] ";
        case LogLevel::CRITICAL: return "[CRITICAL]";
        default:                 return "[UNKNOWN] ";
    }
}