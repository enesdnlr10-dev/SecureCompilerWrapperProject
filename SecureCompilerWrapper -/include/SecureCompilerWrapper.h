#pragma once
#include "CompilerWrapper.h"
#include "SecurityTool.h"
#include "SecurityValidator.h"
#include "ThreatAnalyzer.h"
#include "SecurityLogger.h"
#include "SecurityException.h"
#include "CompileResult.h"
#include <string>
#include <memory>

// ============================================================
//  SecureCompilerWrapper — Ana sınıf
//
//  OOP Konsepti: Çoklu Kalıtım (Multiple Inheritance)
//  CompilerWrapper  → Compiler arayüzünü implement eder
//  SecurityTool     → Güvenlik tarama arayüzünü implement eder
//
//  Bu sınıf tüm bileşenleri bir araya getirir:
//  - Derleme öncesi güvenlik taraması (SecurityValidator)
//  - Derleme sonrası tehdit analizi (ThreatAnalyzer)
//  - Tüm olayların loglanması (SecurityLogger)
// ============================================================

class SecureCompilerWrapper : public CompilerWrapper, public SecurityTool {
public:
    // compilerPath: g++ gibi derleyicinin yolu
    // level: güvenlik seviyesi (1-3)
    explicit SecureCompilerWrapper(const std::string& compilerPath,
                                   int level = 2);

    // ---- CompilerWrapper'dan gelen override'lar ----
    std::string compile(const std::string& sourceFile) override;
    std::string getCompilerName() const override;
    void preBuild(const std::string& sourceFile) override;
    void postBuild(const CompileResult& result) override;

    // ---- SecurityTool'dan gelen override'lar ----
    bool scan(const std::string& target) override;
    std::string getReport() const override;

    // ---- Bu sınıfa özgü metodlar ----
    CompileResult secureCompile(const std::string& sourceFile);
    void printSummary() const;

private:
    // Bileşenler — unique_ptr ile bellek yönetimi (RAII)
    std::unique_ptr<SecurityValidator> validator;
    std::unique_ptr<ThreatAnalyzer>   analyzer;
    SecurityLogger&                    logger;

    // Son derleme sonucu
    CompileResult lastResult;

    // Yardımcı
    std::string buildCompileCommand(const std::string& sourceFile,
                                    const std::string& outputFile) const;
};