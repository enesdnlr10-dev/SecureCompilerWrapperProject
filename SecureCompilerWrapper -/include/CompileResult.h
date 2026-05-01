#pragma once
#include <string>
#include <vector>
 
// ============================================================
//  CompileResult — Derleme sonucu veri yapısı
//
//  OOP Konsepti: Encapsulation
//  Derleme işleminin sonucunu tek bir nesnede toplar.
//  Başarı durumu, çıktı, hatalar ve güvenlik uyarılarını taşır.
// ============================================================
 
struct CompileResult {
    bool        success;            // derleme başarılı mı?
    std::string outputFile;         // oluşturulan çalıştırılabilir dosya
    std::string compilerOutput;     // derleyici ham çıktısı
    std::vector<std::string> errors;        // hata mesajları
    std::vector<std::string> warnings;      // uyarı mesajları
    std::vector<std::string> securityNotes; // güvenlik notları
 
    // Varsayılan constructor
    CompileResult() : success(false) {}
 
    // Özet bilgi döner
    std::string getSummary() const {
        std::string s = success ? "[BASARILI]" : "[BASARISIZ]";
        s += " Hatalar: " + std::to_string(errors.size());
        s += " | Uyarilar: " + std::to_string(warnings.size());
        s += " | Guvenlik notu: " + std::to_string(securityNotes.size());
        return s;
    }
};
 