# 🐧 Linux Syslog Ayrıştırıcı (Linked List ile Dinamik Bellek Yönetimi)

![C](https://img.shields.io/badge/Language-C-blue.svg)
![OS](https://img.shields.io/badge/OS-Linux%20%7C%20Windows-success.svg)
![Data Structure](https://img.shields.io/badge/Data%20Structure-Singly%20Linked%20List-orange.svg)

Bu proje, Linux işletim sistemlerindeki sistem günlüklerini (`syslog`) işlemek, anlamlandırmak ve dinamik bellek yönetimi (Dynamic Memory Allocation) kullanarak hafızada tutmak amacıyla geliştirilmiş bir C dili uygulamasıdır. 

İşletim sistemi logları sürekli büyüyen ve boyutu önceden kestirilemeyen veriler olduğu için, bu projede sabit boyutlu diziler (arrays) yerine **Tek Yönlü Bağlı Liste (Singly Linked List)** veri yapısı tercih edilmiştir.

## 🚀 Projenin Amacı ve Temel Özellikler

* **Veri Ayrıştırma (Parsing):** Karmaşık log metinleri; `Zaman`, `Sunucu Adı`, `Süreç (Process)` ve `Mesaj` olmak üzere anlamlı alt parçalara ayrılır.
* **Dinamik Bellek Yönetimi:** Okunan her yeni log satırı için `malloc()` ile hafızada sadece gerektiği kadar anlık yer ayrılır.
* **Bağlı Liste Mimarisi (Linked List):** Ayrıştırılan veriler bellek üzerinde düğümler (nodes) halinde birbirine bağlanır.
* **Güvenli Bellek Temizliği:** Program sonlanırken tüm düğümler üzerinde gezilerek `free()` fonksiyonu ile bellek temizlenir ve **Memory Leak (Bellek Sızıntısı)** engellenir.

## 📂 Veri Yapısı Tasarımı (Struct Architecture)

Uygulamanın kalbinde yatan `LogNode` veri yapısı, standart Syslog formatına tam uyumlu olacak şekilde aşağıdaki gibi tasarlanmıştır:

```c
typedef struct LogNode {
    char timestamp[32];   // Olayın gerçekleştiği tarih ve saat
    char hostname[64];    // Logu üreten makinenin adı
    char process[64];     // Olayı tetikleyen servis (Örn: sshd, kernel)
    char message[512];    // Gerçekleşen olayın detaylı açıklaması
    struct LogNode* next; // Bir sonraki düğümü gösteren pointer
} LogNode;
```

## ⚙️ Kurulum ve Çalıştırma

Projeyi yerel ortamınızda derleyip test etmek için sisteminizde bir C derleyicisi (GCC vb.) kurulu olmalıdır.

### 1. Repoyu Klonlayın
```bash
git clone https://github.com/KULLANICI_ADINIZ/syslog-parser-c.git
cd syslog-parser-c
```
*(Not: Yukarıdaki linkte yer alan `KULLANICI_ADINIZ` kısmını kendi GitHub kullanıcı adınızla değiştirmeyi unutmayın.)*

### 2. Kodu Derleyin
Windows veya Linux terminalinde GCC kullanarak kaynak kodu derleyin:
```bash
gcc syslog_parser.c -o syslog_parser
```

### 3. Uygulamayı Çalıştırın
```bash
# Windows (PowerShell/CMD) için:
.\syslog_parser.exe

# Linux / macOS için:
./syslog_parser
```

> ⚠️ **Önemli Not:** Programın çalışabilmesi için `.exe` veya derlenmiş dosya ile aynı dizinde, okuyabileceği örnek verileri barındıran bir `ornek_syslog.log` dosyası bulunmalıdır.

## 📊 Örnek Girdi ve Çıktı

**Girdi (`ornek_syslog.log`):**
```text
Oct 13 14:32:01 ubuntu-server sshd[1234]: Accepted password for root
Oct 13 14:35:10 ubuntu-server kernel: [12.3456] USB device connected
```

**Konsol Çıktısı:**
```text
--- SISTEM GUNLUKLERI (SYSLOG) ---
1. ZAMAN: Oct 13 14:32:01 | SUNUCU: ubuntu-server | SUREC: sshd[1234] | MESAJ: Accepted password for root
2. ZAMAN: Oct 13 14:35:10 | SUNUCU: ubuntu-server | SUREC: kernel | MESAJ: [12.3456] USB device connected
----------------------------------
```

## 👨‍💻 Geliştirici
**Abdullah Altunkaynak** *Yazılım Mühendisliği Öğrencisi*
