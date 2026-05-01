#pragma once
#include "SecurityTool.h"
#include <string>
#include <vector>

// ============================================================
//  ThreatAnalyzer — SecurityTool'dan türeyen somut sınıf
//
//  OOP Konsepti: Inheritance + Polymorphism
//  SecurityValidator dosyayı tarar (girdi kontrolü),
//  ThreatAnalyzer ise derleyici ÇIKTISINI analiz eder.
//  İkisi de SecurityTool'dan gelir ama farklı iş yapar —
//  bu polymorphism'in özüdür.
// ============================================================

// Tespit edilen tehdidin türü ve ağırlığı
struct Threat {
    std::string type;        // tehdit türü
    std::string description; // açıklama
    int         severity;    // 1=düşük, 2=orta, 3=kritik
};

class ThreatAnalyzer : public SecurityTool {
public:
    explicit ThreatAnalyzer(int level = 2);

    // SecurityTool'dan override edilen pure virtual metodlar
    bool scan(const std::string& target) override;
    std::string getReport() const override;

    // Bu sınıfa özgü metodlar
    int getThreatCount() const;
    int getHighestSeverity() const;
    std::vector<Threat> getThreats() const;

private:
    std::vector<Threat>      detectedThreats;
    std::vector<std::string> reportLines;

    // Analiz yardımcıları
    void analyzeBufferOverflow(const std::string& content);
    void analyzeFormatString(const std::string& content);
    void analyzeIntegerOverflow(const std::string& content);
    void addThreat(const std::string& type, const std::string& desc, int severity);
};