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
