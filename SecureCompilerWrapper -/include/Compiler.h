#pragma once
#include <string>
 
// ============================================================
//  Compiler — Soyut temel sınıf (Abstract Base Class)
//
//  OOP Konsepti: Abstraction + Polymorphism
//  Tüm derleyicilerin uyması gereken arayüzü tanımlar.
//  "= 0" ile işaretlenen fonksiyonlar pure virtual'dır:
//  bu sınıftan nesne oluşturulamaz, yalnızca miras alınabilir.
// ============================================================
 
class Compiler {
public:
    // Pure virtual: her derleyici kendi derleme yöntemini implement etmeli
    virtual std::string compile(const std::string& sourceFile) = 0;
 
    // Pure virtual: desteklediği dil/standart bilgisi
    virtual std::string getCompilerName() const = 0;
 
    // Virtual destructor — miras alınan sınıflarda bellek sızıntısını önler
    virtual ~Compiler() = default;
 
protected:
    std::string compilerPath;   // derleyici çalıştırılabilir dosyasının yolu
 
    // Protected constructor — sadece alt sınıflar kullanabilir (encapsulation)
    explicit Compiler(const std::string& path) : compilerPath(path) {}
};