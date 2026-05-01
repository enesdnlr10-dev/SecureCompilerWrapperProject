#pragma once
#include <string>
 
// ============================================================
//  SecurityTool — Soyut temel sınıf (Abstract Base Class)
//
//  OOP Konsepti: Abstraction + Encapsulation
//  Tüm güvenlik araçlarının ortak arayüzünü tanımlar.
//  Güvenlik seviyesi (securityLevel) dışarıdan doğrudan
//  erişilemez; getter/setter üzerinden yönetilir.
// ============================================================
 
class SecurityTool {
public:
    // Pure virtual: her güvenlik aracı kendi tarama yöntemini implement etmeli
    virtual bool scan(const std::string& target) = 0;
 
    // Pure virtual: tarama sonuç raporu
    virtual std::string getReport() const = 0;
 
    // Getter — encapsulation: private alana kontrollü erişim
    int getSecurityLevel() const { return securityLevel; }
 
    // Setter — değer aralığını kontrol eder (1-3 arası geçerli)
    void setSecurityLevel(int level) {
        if (level >= 1 && level <= 3)
            securityLevel = level;
    }
 
    virtual ~SecurityTool() = default;
 
protected:
    int securityLevel;  // 1=düşük, 2=orta, 3=yüksek
 
    explicit SecurityTool(int level = 2) : securityLevel(level) {}
};
 