#include "../include/SecurityValidator.h"
#include <fstream>
#include <sstream>
#include <algorithm>
#include <iostream>

// ============================================================
//  Constructor
//  Temel yasaklı anahtar kelimeleri başlangıçta yükler.
// ============================================================
SecurityValidator::SecurityValidator(int level)
    : SecurityTool(level), lastScanResult(false)
{
    // Güvenlik seviyesine göre yasaklı kelimeler eklenir
    forbiddenKeywords = {
        "system(",       // sistem komutu çalıştırma
        "exec(",         // process başlatma
        "popen(",        // pipe ile process açma
        "rm -rf",        // tehlikeli shell komutu
        "__asm__"        // inline assembly
    };

    reportLines.push_back("[SecurityValidator] Baslatildi. Seviye: "
                          + std::to_string(securityLevel));
}

// ============================================================
//  scan() — SecurityTool'dan override edilen ana metod
//  Verilen dosyayı okur ve güvenlik kontrollerinden geçirir.
// ============================================================
bool SecurityValidator::scan(const std::string& target) {
    reportLines.clear();
    reportLines.push_back("--- Tarama Basladi: " + target + " ---");

    // 1. Dosya uzantısı kontrolü
    if (!checkFileExtension(target)) {
        reportLines.push_back("[HATA] Gecersiz dosya uzantisi. Sadece .cpp ve .h kabul edilir.");
        lastScanResult = false;
        return false;
    }
    reportLines.push_back("[OK] Dosya uzantisi gecerli.");

    // 2. Dosyayı oku
    std::string content = readFile(target);
    if (content.empty()) {
        reportLines.push_back("[HATA] Dosya okunamadi veya bos.");
        lastScanResult = false;
        return false;
    }
    reportLines.push_back("[OK] Dosya okundu. Boyut: "
                          + std::to_string(content.size()) + " karakter.");

    // 3. Yasaklı anahtar kelime kontrolü
    if (!checkForbiddenKeywords(content)) {
        // checkForbiddenKeywords içinden zaten rapor eklendi
        lastScanResult = false;
        return false;
    }
    reportLines.push_back("[OK] Yasakli anahtar kelime bulunamadi.");

    reportLines.push_back("--- Tarama Tamamlandi: TEMIZ ---");
    lastScanResult = true;
    return true;
}

// ============================================================
//  getReport() — SecurityTool'dan override edilen metod
// ============================================================
std::string SecurityValidator::getReport() const {
    std::string report;
    for (const auto& line : reportLines)
        report += line + "\n";
    return report;
}

// ============================================================
//  isFileValid() — Dosyanın var olup olmadığını kontrol eder
// ============================================================
bool SecurityValidator::isFileValid(const std::string& filePath) const {
    std::ifstream f(filePath);
    return f.good();
}

// ============================================================
//  addForbiddenKeyword() — Çalışma sırasında yeni yasaklı
//  kelime eklenebilir (genişletilebilirlik)
// ============================================================
void SecurityValidator::addForbiddenKeyword(const std::string& keyword) {
    forbiddenKeywords.push_back(keyword);
    reportLines.push_back("[+] Yasakli kelime eklendi: " + keyword);
}

// ============================================================
//  PRIVATE METODLAR
// ============================================================

bool SecurityValidator::checkFileExtension(const std::string& filePath) const {
    if (filePath.size() < 4) return false;
    std::string ext4 = filePath.substr(filePath.size() - 4);
    std::string ext2 = filePath.substr(filePath.size() - 2);
    return (ext4 == ".cpp" || ext2 == ".h");
}

bool SecurityValidator::checkForbiddenKeywords(const std::string& content) const {
    for (const auto& keyword : forbiddenKeywords) {
        if (content.find(keyword) != std::string::npos) {
            // const_cast olmadan reportLines'a yazamayız —
            // burada sadece false dönüp caller raporu ekliyor
            return false;
        }
    }
    return true;
}

std::string SecurityValidator::readFile(const std::string& filePath) const {
    std::ifstream file(filePath);
    if (!file.is_open()) return "";

    std::stringstream buffer;
    buffer << file.rdbuf();
    return buffer.str();
}