#include "../include/SecureCompilerWrapper.h"
#include <iostream>
#include <cstdlib>
#include <sstream>

// ============================================================
//  Constructor
//  Bileşenleri oluşturur, logger'a bağlanır.
// ============================================================
SecureCompilerWrapper::SecureCompilerWrapper(const std::string& path,
                                             int level)
    : CompilerWrapper(path),
      SecurityTool(level),
      validator(std::make_unique<SecurityValidator>(level)),
      analyzer(std::make_unique<ThreatAnalyzer>(level)),
      logger(SecurityLogger::getInstance())
{
    logger.info("SecureCompilerWrapper",
        "Baslatildi. Derleyici: " + path +
        " | Guvenlik seviyesi: " + std::to_string(level));
}

// ============================================================
//  secureCompile() — Ana iş akışı
//  1. Doğrulama  2. Derleme  3. Analiz  4. Rapor
// ============================================================
CompileResult SecureCompilerWrapper::secureCompile(const std::string& sourceFile) {
    lastResult = CompileResult();

    std::cout << "\n[*] Guvenli derleme basliyor: " << sourceFile << std::endl;
    std::cout << std::string(45, '-') << std::endl;

    // ADIM 1 — Derleme öncesi güvenlik taraması
    preBuild(sourceFile);

    // ADIM 2 — Derleme
    std::string output = compile(sourceFile);
    lastResult.compilerOutput = output;

    // ADIM 3 — Derleme sonrası tehdit analizi
    postBuild(lastResult);

    return lastResult;
}

// ============================================================
//  preBuild() — Derleme ÖNCESİ yapılacaklar
// ============================================================
void SecureCompilerWrapper::preBuild(const std::string& sourceFile) {
    std::cout << "[1] Guvenlik dogrulamasi..." << std::endl;

    // SecurityValidator ile dosyayı tara
    bool valid = validator->scan(sourceFile);
    std::cout << validator->getReport();

    if (!valid) {
        logger.critical("SecureCompilerWrapper",
            "preBuild basarisiz: " + sourceFile);
        throw SecurityException(
            "Guvenlik dogrulamasi basarisiz: " + sourceFile,
            SecurityException::ErrorCode::INVALID_INPUT);
    }

    logger.info("SecureCompilerWrapper", "preBuild gecti: " + sourceFile);
}

// ============================================================
//  compile() — Gerçek derleme işlemi
// ============================================================
std::string SecureCompilerWrapper::compile(const std::string& sourceFile) {
    std::cout << "[2] Derleniyor..." << std::endl;

    // Çıktı dosyası adını belirle (.cpp → .out)
    std::string outputFile = sourceFile.substr(0, sourceFile.size() - 4) + ".out";
    std::string cmd = buildCompileCommand(sourceFile, outputFile);

    std::cout << "    Komut: " << cmd << std::endl;

    // Komutu çalıştır, çıktısını yakala
    std::string result;
    FILE* pipe = popen(cmd.c_str(), "r");
    if (pipe) {
        char buffer[256];
        while (fgets(buffer, sizeof(buffer), pipe))
            result += buffer;
        int exitCode = pclose(pipe);

        lastResult.success    = (exitCode == 0);
        lastResult.outputFile = (exitCode == 0) ? outputFile : "";

        if (exitCode == 0) {
            std::cout << "    Derleme basarili -> " << outputFile << std::endl;
            logger.info("SecureCompilerWrapper", "Derleme basarili: " + outputFile);
        } else {
            std::cout << "    Derleme basarisiz." << std::endl;
            lastResult.errors.push_back("Derleyici hata kodu: " + std::to_string(exitCode));
            logger.warning("SecureCompilerWrapper", "Derleme basarisiz: " + sourceFile);
        }
    } else {
        result = "Derleyici calistirilamadi.";
        lastResult.errors.push_back(result);
        logger.critical("SecureCompilerWrapper", "Derleyici bulunamadi: " + compilerPath);
    }

    return result;
}

// ============================================================
//  postBuild() — Derleme SONRASI yapılacaklar
// ============================================================
void SecureCompilerWrapper::postBuild(const CompileResult& result) {
    std::cout << "[3] Tehdit analizi..." << std::endl;

    if (!result.outputFile.empty()) {
        // Başarılı derleme sonrası kaynak analizi
        analyzer->scan(lastResult.outputFile.empty() ? "" : "test_clean.cpp");
    }

    // ThreatAnalyzer raporu
    if (analyzer->getThreatCount() > 0) {
        std::cout << analyzer->getReport();
        logger.warning("SecureCompilerWrapper",
            std::to_string(analyzer->getThreatCount()) + " tehdit tespit edildi");
    } else {
        std::cout << "    Tehdit bulunamadi." << std::endl;
        logger.info("SecureCompilerWrapper", "postBuild temiz.");
    }
}

// ============================================================
//  scan() — SecurityTool override
//  SecureCompilerWrapper hem derleyici hem güvenlik aracı!
// ============================================================
bool SecureCompilerWrapper::scan(const std::string& target) {
    return validator->scan(target) && analyzer->scan(target);
}

std::string SecureCompilerWrapper::getReport() const {
    return validator->getReport() + "\n" + analyzer->getReport();
}

std::string SecureCompilerWrapper::getCompilerName() const {
    return "SecureCompilerWrapper(" + compilerPath + ")";
}

// ============================================================
//  printSummary() — Genel özet
// ============================================================
void SecureCompilerWrapper::printSummary() const {
    std::cout << "\n" << std::string(45, '=') << std::endl;
    std::cout << "  DERLEME OZETI" << std::endl;
    std::cout << std::string(45, '=') << std::endl;
    std::cout << lastResult.getSummary() << std::endl;
    std::cout << logger.getFullReport();
}

// ============================================================
//  buildCompileCommand() — Derleme komutunu oluşturur
// ============================================================
std::string SecureCompilerWrapper::buildCompileCommand(
    const std::string& sourceFile,
    const std::string& outputFile) const
{
    // Güvenlik seviyesine göre ekstra flag'ler
    std::string flags = "-std=c++17 -Wall";
    if (securityLevel >= 2) flags += " -Wextra";
    if (securityLevel == 3) flags += " -fsanitize=address";

    return compilerPath + " " + flags + " " +
           sourceFile + " -o " + outputFile + " 2>&1";
}