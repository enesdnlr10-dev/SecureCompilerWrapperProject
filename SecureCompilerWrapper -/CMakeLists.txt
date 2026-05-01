cmake_minimum_required(VERSION 3.10)

# Proje adı ve dili
project(SecureCompilerWrapper VERSION 1.0 LANGUAGES CXX)

# C++17 standardı zorunlu
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

# Derleme uyarı flagleri
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -Wextra")

# Header dosyalarının yolu
include_directories(include)

# Kaynak dosyalar
set(SOURCES
    src/main.cpp
    src/SecurityValidator.cpp
    src/ThreatAnalyzer.cpp
    src/SecurityLogger.cpp
    src/SecureCompilerWrapper.cpp
)

# Çalıştırılabilir dosya oluştur
add_executable(SecureCompilerWrapper ${SOURCES})
