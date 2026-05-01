#pragma once
#include <string>
#include <vector>
#include <ctime>

// ============================================================
//  SecurityLogger — Bağımsız loglama sınıfı
//
//  OOP Konsepti: Encapsulation + Singleton Pattern
//  Tüm güvenlik olaylarını zaman damgasıyla kaydeder.
//  Singleton: programda tek bir logger nesnesi olmalı,
//  her yerden aynı nesneye erişilmeli.
// ============================================================

// Log seviyesi
enum class LogLevel {
    INFO,
    WARNING,
    CRITICAL
};

// Tek bir log kaydı
struct LogEntry {
    std::string timestamp;
    LogLevel    level;
    std::string source;   // hangi sınıftan geldi
    std::string message;
};

class SecurityLogger {
public:
    // Singleton erişim noktası — tek nesneyi döner
    static SecurityLogger& getInstance();

    // Log ekleme metodları
    void log(LogLevel level, const std::string& source, const std::string& message);
    void info    (const std::string& source, const std::string& msg);
    void warning (const std::string& source, const std::string& msg);
    void critical(const std::string& source, const std::string& msg);

    // Rapor ve sorgulama
    std::string getFullReport() const;
    int getEntryCount() const;
    int getCriticalCount() const;
    void clear();

private:
    // Private constructor — dışarıdan new SecurityLogger() yapılamaz
    SecurityLogger() = default;

    // Kopyalamayı engelle (Singleton için zorunlu)
    SecurityLogger(const SecurityLogger&) = delete;
    SecurityLogger& operator=(const SecurityLogger&) = delete;

    std::vector<LogEntry> entries;

    // Yardımcı
    std::string getCurrentTime() const;
    std::string levelToString(LogLevel level) const;
};