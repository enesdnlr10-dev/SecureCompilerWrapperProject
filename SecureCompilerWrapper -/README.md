# SecureCompilerWrapper

OOP dersi bitirme projesi — C++17 ile geliştirilmiş güvenlik odaklı derleyici sarmalayıcı.

---

## Proje Hakkında

Bu proje, bir C++ kaynak dosyasını doğrudan derlemek yerine önce bir dizi güvenlik kontrolünden geçiren, ardından derleyen ve sonuçları loglayan bir araç takımıdır. Gerçek dünyada benzer araçlar CI/CD pipeline'larında kullanılmaktadır.

---

## Sınıf Diyagramı

```
«abstract»          «abstract»          «abstract»
Compiler            SecurityTool        CompilerWrapper
    |                    |                    |
    └────────────────────┴────────────────────┘
                         |
                SecureCompilerWrapper   ← Ana sınıf
                /        |        \
    SecurityValidator  ThreatAnalyzer  SecurityLogger
                                           (Singleton)
    SecurityException  ←  Hata yönetimi
    CompileResult      ←  Sonuç veri yapısı
```

---

## OOP Konseptleri

| Konsept | Sınıf / Kullanım |
|---|---|
| **Abstraction** | `Compiler`, `SecurityTool`, `CompilerWrapper` — pure virtual metodlar (`= 0`) |
| **Inheritance** | `SecurityValidator`, `ThreatAnalyzer` → `SecurityTool`'dan türer |
| **Multiple Inheritance** | `SecureCompilerWrapper` → hem `CompilerWrapper` hem `SecurityTool`'dan türer |
| **Polymorphism** | `scan()`, `compile()`, `getReport()` — override ile farklı davranış |
| **Encapsulation** | Private alanlar, getter/setter ile kontrollü erişim |
| **Exception Handling** | `SecurityException` → `std::runtime_error`'dan türer, try/catch ile yakalanır |
| **Singleton Pattern** | `SecurityLogger::getInstance()` — tek nesne, global erişim |
| **RAII** | `unique_ptr` ile otomatik bellek yönetimi |

---

## Dosya Yapısı

```
SecureCompilerWrapper/
├── CMakeLists.txt
├── README.md
├── include/
│   ├── Compiler.h                  soyut derleyici arayüzü
│   ├── SecurityTool.h              soyut güvenlik aracı arayüzü
│   ├── CompilerWrapper.h           soyut sarmalayıcı arayüzü
│   ├── SecureCompilerWrapper.h     ana sınıf
│   ├── SecurityValidator.h         dosya doğrulama
│   ├── ThreatAnalyzer.h            tehdit analizi
│   ├── SecurityLogger.h            olay loglama (Singleton)
│   ├── SecurityException.h         özel hata sınıfı
│   └── CompileResult.h             derleme sonuç yapısı
└── src/
    ├── main.cpp
    ├── SecureCompilerWrapper.cpp
    ├── SecurityValidator.cpp
    ├── ThreatAnalyzer.cpp
    └── SecurityLogger.cpp
```

---

## Derleme ve Çalıştırma

### CMake ile (önerilen)
```bash
mkdir build
cd build
cmake ..
cmake --build .
./SecureCompilerWrapper
```

### Manuel olarak
```bash
g++ -std=c++17 -Wall src/main.cpp src/SecurityValidator.cpp src/ThreatAnalyzer.cpp src/SecurityLogger.cpp src/SecureCompilerWrapper.cpp -o program
./program
```

---

## İş Akışı

```
Kaynak Dosya (.cpp)
        │
        ▼
[1] SecurityValidator   →  Yasaklı anahtar kelime ve uzantı kontrolü
        │ geçerse
        ▼
[2] g++ Derleyici       →  Gerçek derleme işlemi
        │
        ▼
[3] ThreatAnalyzer      →  Buffer overflow, format string, integer overflow analizi
        │
        ▼
[4] SecurityLogger      →  Tüm olaylar zaman damgasıyla loglanır
        │
        ▼
    CompileResult       →  Sonuç: başarı/hata/uyarı/güvenlik notu
```

---

## Örnek Çıktı

```
[*] Guvenli derleme basliyor: hello.cpp
[1] Guvenlik dogrulamasi... TEMIZ
[2] Derleniyor...          BASARILI
[3] Tehdit analizi...      TEMIZ

[BASARILI] Hatalar: 0 | Uyarilar: 0 | Guvenlik notu: 0
```

---

## Gereksinimler

- g++ (GCC 9+)
- CMake 3.10+
- C++17 desteği
