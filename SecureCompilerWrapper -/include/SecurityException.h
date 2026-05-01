#pragma once
#include <stdexcept>
#include <string>
 
// ============================================================
//  SecurityException — Özel hata sınıfı
//
//  OOP Konsepti: Inheritance + Exception Handling
//  std::runtime_error'dan miras alır.
//  Güvenlik ihlali tespit edildiğinde fırlatılır.
// ============================================================
 
class SecurityException : public std::runtime_error {
public:
    // Hata kodu türleri
    enum class ErrorCode {
        INVALID_INPUT,        // geçersiz kaynak dosya
        PERMISSION_DENIED,    // yetersiz izin
        THREAT_DETECTED,      // tehdit tespit edildi
        COMPILER_ERROR        // derleyici hatası
    };
 
    SecurityException(const std::string& message, ErrorCode code)
        : std::runtime_error(message), errorCode(code) {}
 
    // Hata kodunu döner
    ErrorCode getErrorCode() const { return errorCode; }
 
    // Hata kodunu okunabilir string'e çevirir
    std::string getErrorCodeName() const {
        switch (errorCode) {
            case ErrorCode::INVALID_INPUT:     return "INVALID_INPUT";
            case ErrorCode::PERMISSION_DENIED: return "PERMISSION_DENIED";
            case ErrorCode::THREAT_DETECTED:   return "THREAT_DETECTED";
            case ErrorCode::COMPILER_ERROR:    return "COMPILER_ERROR";
            default:                           return "UNKNOWN";
        }
    }
 
private:
    ErrorCode errorCode;
};