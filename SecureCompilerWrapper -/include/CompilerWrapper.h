#pragma once
#include "Compiler.h"
#include "CompileResult.h"
#include <string>

// ============================================================
//  CompilerWrapper — Soyut temel sınıf
//
//  OOP Konsepti: Abstraction + Inheritance
//  Bir derleyiciyi "sarmalayan" wrapper sınıfların
//  uyması gereken arayüzü tanımlar.
//  Compiler'dan miras alır ve üstüne wrap davranışı ekler.
// ============================================================

class CompilerWrapper : public Compiler {
public:
    // Pure virtual: derleme öncesi hazırlık
    virtual void preBuild(const std::string& sourceFile) = 0;

    // Pure virtual: derleme sonrası temizlik/kontrol
    virtual void postBuild(const CompileResult& result) = 0;

    virtual ~CompilerWrapper() = default;

protected:
    explicit CompilerWrapper(const std::string& path)
        : Compiler(path) {}
};