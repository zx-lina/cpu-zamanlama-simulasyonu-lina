#include <stdio.h>

int main() {
    int n = 0, quantum = 0, i, j, gecici;
    int calisma[10], sjf_no[10], sjf_sure[10], kalan[10], bitis[10];
    int zaman, sure, bitmeyen, toplam_bekleme, toplam_donus;
    double fcfs_ort, sjf_ort, rr_ort, en_az;

    printf("=== CPU ZAMANLAMA SIMULASYONU ===\n");
    printf("Surec sayisini girin (1-10): ");
    scanf("%d", &n);
    if (n < 1 || n > 10) {
        printf("Surec sayisi 1 ile 10 arasinda olmalidir\n");
        return 0;
    }
    for (i = 0; i < n; i++) {
        calisma[i] = 0;
        printf("P%d surecinin calisma suresini girin: ", i + 1);
        scanf("%d", &calisma[i]);
        if (calisma[i] < 1) {
            printf("Calisma suresi 0'dan buyuk olmalidir\n");
            return 0;
        }
    }
    printf("Round Robin icin quantum degerini girin: ");
    scanf("%d", &quantum);
    if (quantum < 1) {
        printf("Quantum 0'dan buyuk olmalidir\n");
        return 0;
    }

    printf("\n--- FCFS (Ilk gelen ilk calisir) ---\n");
    zaman = 0;
    toplam_bekleme = 0;
    toplam_donus = 0;
    printf("Gantt:");
    for (i = 0; i < n; i++) {
        printf(" P%d(%d-%d)", i + 1, zaman, zaman + calisma[i]);
        toplam_bekleme = toplam_bekleme + zaman;
        zaman = zaman + calisma[i];
        toplam_donus = toplam_donus + zaman;
    }
    fcfs_ort = (double) toplam_bekleme / n;
    printf("\nOrtalama bekleme: %.2f   Ortalama donus: %.2f\n", fcfs_ort, (double) toplam_donus / n);

    printf("\n--- SJF (En kisa is once) ---\n");
    for (i = 0; i < n; i++) {
        sjf_no[i] = i + 1;
        sjf_sure[i] = calisma[i];
    }
    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - 1 - i; j++) {
            if (sjf_sure[j] > sjf_sure[j + 1]) {
                gecici = sjf_sure[j];
                sjf_sure[j] = sjf_sure[j + 1];
                sjf_sure[j + 1] = gecici;
                gecici = sjf_no[j];
                sjf_no[j] = sjf_no[j + 1];
                sjf_no[j + 1] = gecici;
            }
        }
    }
    zaman = 0;
    toplam_bekleme = 0;
    toplam_donus = 0;
    printf("Gantt:");
    for (i = 0; i < n; i++) {
        printf(" P%d(%d-%d)", sjf_no[i], zaman, zaman + sjf_sure[i]);
        toplam_bekleme = toplam_bekleme + zaman;
        zaman = zaman + sjf_sure[i];
        toplam_donus = toplam_donus + zaman;
    }
    sjf_ort = (double) toplam_bekleme / n;
    printf("\nOrtalama bekleme: %.2f   Ortalama donus: %.2f\n", sjf_ort, (double) toplam_donus / n);

    printf("\n--- Round Robin (quantum = %d) ---\n", quantum);
    for (i = 0; i < n; i++)
        kalan[i] = calisma[i];
    zaman = 0;
    bitmeyen = n;
    printf("Gantt:");
    while (bitmeyen > 0) {
        for (i = 0; i < n; i++) {
            if (kalan[i] > 0) {
                if (kalan[i] > quantum)
                    sure = quantum;
                else
                    sure = kalan[i];
                printf(" P%d(%d-%d)", i + 1, zaman, zaman + sure);
                zaman = zaman + sure;
                kalan[i] = kalan[i] - sure;
                if (kalan[i] == 0) {
                    bitis[i] = zaman;
                    bitmeyen = bitmeyen - 1;
                }
            }
        }
    }
    toplam_bekleme = 0;
    toplam_donus = 0;
    for (i = 0; i < n; i++) {
        toplam_bekleme = toplam_bekleme + bitis[i] - calisma[i];
        toplam_donus = toplam_donus + bitis[i];
    }
    rr_ort = (double) toplam_bekleme / n;
    printf("\nOrtalama bekleme: %.2f   Ortalama donus: %.2f\n", rr_ort, (double) toplam_donus / n);

    en_az = fcfs_ort;
    if (sjf_ort < en_az)
        en_az = sjf_ort;
    if (rr_ort < en_az)
        en_az = rr_ort;
    printf("\nSONUC: En az ortalama bekleme:");
    if (fcfs_ort == en_az)
        printf(" FCFS");
    if (sjf_ort == en_az)
        printf(" SJF");
    if (rr_ort == en_az)
        printf(" Round Robin");
    printf(" (%.2f)\n", en_az);
    return 0;
}
