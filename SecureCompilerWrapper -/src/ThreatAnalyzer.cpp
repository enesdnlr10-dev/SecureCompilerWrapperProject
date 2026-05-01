#include "../include/ThreatAnalyzer.h"
#include <fstream>
#include <sstream>

// ============================================================
//  Constructor
// ============================================================
ThreatAnalyzer::ThreatAnalyzer(int level)
    : SecurityTool(level)
{
    reportLines.push_back("[ThreatAnalyzer] Baslatildi. Seviye: "
                          + std::to_string(securityLevel));
}

// ============================================================
//  scan() — SecurityTool'dan override
//  Kaynak dosyayı okur, bilinen tehdit kalıplarını arar.
// ============================================================
bool ThreatAnalyzer::scan(const std::string& target) {
    detectedThreats.clear();
    reportLines.clear();
    reportLines.push_back("--- Tehdit Analizi Basladi: " + target + " ---");

    // Dosyayı oku
    std::ifstream file(target);
    if (!file.is_open()) {
        reportLines.push_back("[HATA] Dosya acilamadi: " + target);
        return false;
    }
    std::stringstream buffer;
    buffer << file.rdbuf();
    std::string content = buffer.str();

    // Tehdit analizleri — seviyeye göre derinlik artar
    analyzeBufferOverflow(content);
    analyzeFormatString(content);
    if (securityLevel >= 2) analyzeIntegerOverflow(content);

    // Sonuç
    if (detectedThreats.empty()) {
        reportLines.push_back("[OK] Hicbir tehdit tespit edilmedi.");
        reportLines.push_back("--- Analiz Tamamlandi: TEMIZ ---");
        return true;
    }

    reportLines.push_back("--- Analiz Tamamlandi: " +
                          std::to_string(detectedThreats.size()) +
                          " TEHDIT TESPIT EDILDI ---");
    return false;
}

// ============================================================
//  getReport() — SecurityTool'dan override
// ============================================================
std::string ThreatAnalyzer::getReport() const {
    std::string report;
    for (const auto& line : reportLines)
        report += line + "\n";
    return report;
}

// ============================================================
//  Yardımcı getter metodlar
// ============================================================
int ThreatAnalyzer::getThreatCount() const {
    return static_cast<int>(detectedThreats.size());
}

int ThreatAnalyzer::getHighestSeverity() const {
    int highest = 0;
    for (const auto& t : detectedThreats)
        if (t.severity > highest) highest = t.severity;
    return highest;
}

std::vector<Threat> ThreatAnalyzer::getThreats() const {
    return detectedThreats;
}

// ============================================================
//  PRIVATE — Tehdit analiz metodları
// ============================================================

void ThreatAnalyzer::analyzeBufferOverflow(const std::string& content) {
    // gets() kullanımı — tampon taşması riski
    if (content.find("gets(") != std::string::npos)
        addThreat("BUFFER_OVERFLOW", "gets() kullanimi tespit edildi, fgets() kullanin", 3);

    // strcpy kullanımı — boyut kontrolsüz kopyalama
    if (content.find("strcpy(") != std::string::npos)
        addThreat("BUFFER_OVERFLOW", "strcpy() kullanimi, strncpy() tercih edilmeli", 2);
}

void ThreatAnalyzer::analyzeFormatString(const std::string& content) {
    // printf(degisken) — format string saldırısı
    if (content.find("printf(str") != std::string::npos ||
        content.find("printf(buf") != std::string::npos)
        addThreat("FORMAT_STRING", "printf() dogrudan degisken aliyor, format belirtin", 2);
}

void ThreatAnalyzer::analyzeIntegerOverflow(const std::string& content) {
    // INT_MAX ile karşılaştırma yapılmadan büyük aritmetik
    if (content.find("INT_MAX") == std::string::npos &&
        content.find("size_t") == std::string::npos &&
        content.find("* 1024") != std::string::npos)
        addThreat("INTEGER_OVERFLOW", "Buyuk carpma islemi, tasma kontrolu eksik olabilir", 1);
}

void ThreatAnalyzer::addThreat(const std::string& type,
                                const std::string& desc,
                                int severity)
{
    Threat t;
    t.type        = type;
    t.description = desc;
    t.severity    = severity;
    detectedThreats.push_back(t);

    std::string sevStr = (severity == 3) ? "[KRITIK]" :
                         (severity == 2) ? "[ORTA]"   : "[DUSUK]";
    reportLines.push_back(sevStr + " " + type + ": " + desc);
}