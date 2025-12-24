#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <windows.h> // Sleep ve terminal ayarlarý için

#define RENK_YESIL   "\x1b[32m"
#define RENK_KIRMIZI "\x1b[31m"
#define RENK_SARI    "\x1b[33m"
#define RENK_MAVI    "\x1b[34m"
#define RENK_SIFIRLA "\x1b[0m"

void ekraniTemizle() {
    // Windows için ekraný temizleme komutu
    system("cls");
}

int main() {
    // Windows renk desteðini aç
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD dwMode = 0;
    GetConsoleMode(hOut, &dwMode);
    dwMode |= 0x0004;
    SetConsoleMode(hOut, dwMode);

    int kat = 12; // Aðacýn boyutu
    srand(time(NULL));

    printf("Animasyon basliyor... Durdurmak icin Ctrl+C yapabilirsin.\n");
    Sleep(1000);

    while(1) { // Sonsuz döngü (Yanýp sönme efekti için)
        ekraniTemizle();
        
        // 1. Aðacýn tepesindeki yýldýz
        for(int j = 0; j < kat - 1; j++) printf(" ");
        printf("%s%s%s\n", RENK_SARI, "W", RENK_SIFIRLA);

        // 2. Aðacýn gövdesi (Yapraklar ve Süsler)
        for (int i = 1; i < kat; i++) {
            for (int j = 1; j <= kat - i; j++) printf(" ");
            
            for (int j = 1; j <= (2 * i - 1); j++) {
                int r = rand() % 15;
                if (j == 1) printf("%s/%s", RENK_YESIL, RENK_SIFIRLA); // Sol kenar
                else if (j == (2 * i - 1)) printf("%s\\%s", RENK_YESIL, RENK_SIFIRLA); // Sað kenar
                else if (r == 1) printf("%s@%s", RENK_KIRMIZI, RENK_SIFIRLA); // Kýrmýzý süs
                else if (r == 2) printf("%so%s", RENK_MAVI, RENK_SIFIRLA);    // Mavi süs
                else printf("%s*%s", RENK_YESIL, RENK_SIFIRLA);              // Yaprak
            }
            printf("\n");
        }

        // 3. Aðacýn kökü
        for (int i = 0; i < 2; i++) {
            for (int j = 0; j < kat - 2; j++) printf(" ");
            printf("%s| |%s\n", RENK_SARI, RENK_SIFIRLA);
        }

        printf("\n  Mutlu Yillar!  \n");
        
        Sleep(500); // 500 milisaniye bekle (Yarým saniye)
    }

    return 0;
}
