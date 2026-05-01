#include <iostream>
#include <fstream>
#include "../include/SecureCompilerWrapper.h"

void createTestFile(const std::string& path, const std::string& content) {
    std::ofstream f(path);
    f << content;
}

int main() {
    std::cout << "==============================" << std::endl;
    std::cout << "  SecureCompilerWrapper v0.5  " << std::endl;
    std::cout << "==============================" << std::endl;

    // Ana nesneyi oluştur — g++ derleyicisi, seviye 2
    SecureCompilerWrapper scw("g++", 2);

    // ---- TEST 1: Temiz dosya — başarılı derleme bekliyoruz ----
    std::cout << "\n>>> TEST 1: Temiz ve guvenli dosya" << std::endl;
    createTestFile("hello.cpp",
        "#include <iostream>\n"
        "int main() {\n"
        "  std::cout << \"Merhaba!\" << std::endl;\n"
        "  return 0;\n"
        "}\n");

    try {
        CompileResult r1 = scw.secureCompile("hello.cpp");
        scw.printSummary();
    } catch (const SecurityException& e) {
        std::cout << "[EXCEPTION] " << e.getErrorCodeName()
                  << ": " << e.what() << std::endl;
    }

    // ---- TEST 2: Yasaklı komut içeren dosya ----
    std::cout << "\n>>> TEST 2: Yasakli komut iceren dosya" << std::endl;
    createTestFile("bad.cpp",
        "#include <cstdlib>\n"
        "int main() { system(\"ls\"); return 0; }\n");

    try {
        CompileResult r2 = scw.secureCompile("bad.cpp");
        scw.printSummary();
    } catch (const SecurityException& e) {
        std::cout << "[EXCEPTION YAKALANDI] " << e.getErrorCodeName()
                  << ": " << e.what() << std::endl;
    }

    // ---- Son logger raporu ----
    std::cout << "\n>>> GENEL LOG RAPORU" << std::endl;
    std::cout << SecurityLogger::getInstance().getFullReport();

    return 0;
}