#pragma once
#include "SecurityTool.h"
#include "SecurityException.h"
#include <string>
#include <vector>
 
// ============================================================
//  SecurityValidator — SecurityTool'dan türeyen somut sınıf
//
//  OOP Konsepti: Inheritance + Polymorphism + Encapsulation
//  SecurityTool'un soyut metodlarını burada implement ediyoruz.
//  Kaynak kodun güvenli olup olmadığını kontrol eder.
// ============================================================
 
class SecurityValidator : public SecurityTool {
public:
    explicit SecurityValidator(int level = 2);
 
    // SecurityTool'dan gelen pure virtual metodları implement ediyoruz
    bool scan(const std::string& target) override;
    std::string getReport() const override;
 
    // Bu sınıfa özgü ek metodlar
    bool isFileValid(const std::string& filePath) const;
    void addForbiddenKeyword(const std::string& keyword);
 
private:
    std::vector<std::string> forbiddenKeywords;  // yasaklı anahtar kelimeler
    std::vector<std::string> reportLines;         // tarama raporu satırları
    bool lastScanResult;
 
    // Yardımcı private metodlar (dışarıdan erişilmemeli)
    bool checkForbiddenKeywords(const std::string& content) const;
    bool checkFileExtension(const std::string& filePath) const;
    std::string readFile(const std::string& filePath) const;
};
 