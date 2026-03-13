#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// 1. Bağlı Liste Düğümü (Node) Yapısı
typedef struct LogNode {
    char timestamp[32];
    char hostname[64];
    char process[64];
    char message[512];
    struct LogNode* next;
} LogNode;

// 2. Bağlı Listenin Sonuna Yeni Log Ekleme Fonksiyonu
LogNode* add_log(LogNode* head, char* ts, char* host, char* proc, char* msg) {
    // Yeni düğüm için bellekten yer ayırıyoruz
    LogNode* newNode = (LogNode*)malloc(sizeof(LogNode));
    if (newNode == NULL) {
        printf("Bellek ayirma hatasi!\n");
        return head;
    }

    // Verileri düğüme kopyalıyoruz
    strcpy(newNode->timestamp, ts);
    strcpy(newNode->hostname, host);
    strcpy(newNode->process, proc);
    strcpy(newNode->message, msg);
    newNode->next = NULL; // Son düğüm olacağı için next NULL

    // Eğer liste boşsa, yeni düğüm listenin başı (head) olur
    if (head == NULL) {
        return newNode;
    }

    // Liste boş değilse, en sona kadar gidip düğümü ekliyoruz
    LogNode* current = head;
    while (current->next != NULL) {
        current = current->next;
    }
    current->next = newNode;
    
    return head;
}

// 3. Bağlı Listeyi Ekrana Yazdırma Fonksiyonu
void print_logs(LogNode* head) {
    LogNode* current = head;
    int count = 1;
    
   printf("\n--- SISTEM GUNLUKLERI (SYSLOG) ---\n");
    while (current != NULL) {
        printf("%d. ZAMAN: %s | SUNUCU: %s | SUREC: %s | MESAJ: %s\n", 
               count, current->timestamp, current->hostname, current->process, current->message);
        current = current->next;
        count++;
    }
    printf("----------------------------------\n");
}

// 4. Belleği Temizleme Fonksiyonu (Memory Leak Önlemek İçin)
void free_list(LogNode* head) {
    LogNode* current = head;
    LogNode* next_node;

    while (current != NULL) {
        next_node = current->next;
        free(current);
        current = next_node;
    }
}

// ANA PROGRAM
int main() {
    LogNode* head = NULL; // Bağlı listenin başlangıç noktası
    FILE *file;
    char buffer[1024];

    // Örnek bir log dosyası açıyoruz (Gerçek hayatta /var/log/syslog olabilir)
    // Dosya okuma modunda (r) açılır
    file = fopen("ornek_syslog.log", "r");
    if (file == NULL) {
        printf("Hata: Log dosyasi bulunamadi! Lutfen ayni dizinde 'ornek_syslog.log' adli bir dosya olusturun.\n");
        return 1;
    }

    // Dosyayı satır satır okuma
    while (fgets(buffer, sizeof(buffer), file) != NULL) {
        char month[4], day[3], time[9], host[64], proc[64], msg[512];
        char timestamp[32];

        // sscanf ile syslog formatını ayrıştırıyoruz (Parsing)
        // Standart Syslog Formatı Örneği: Oct 13 14:32:01 ubuntu-server sshd[123]: Accepted password...
        if (sscanf(buffer, "%3s %2s %8s %63s %63[^:]: %511[^\n]", month, day, time, host, proc, msg) == 6) {
            // Tarih ve saati tek bir string'de birleştiriyoruz
            sprintf(timestamp, "%s %s %s", month, day, time);
            
            // Ayrıştırılan veriyi bağlı listeye ekliyoruz
            head = add_log(head, timestamp, host, proc, msg);
        }
    }

    fclose(file); // Dosyayı kapat

    // Listeyi ekrana yazdır
    print_logs(head);

    // İşimiz bitince belleği temizle
    free_list(head);

    return 0;
}