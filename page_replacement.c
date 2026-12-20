/*
 * Sayfa Degistirme (Page Replacement) Simulatoru - Isletim Sistemleri Final Projesi
 * Algoritmalar: FIFO, LRU, Optimal
 * Derleme   : gcc page_replacement.c -o page_replacement
 * Calistirma: ./page_replacement   (cerceve sayisi ve sayfa dizisi kullanicidan alinir)
 */
#include <stdio.h>
#include <stdlib.h>

#define MAX_F 7     /* en fazla cerceve (frame) sayisi */
#define MAX_N 15    /* en fazla referans sayisi        */

enum { FIFO, LRU, OPT };

static void flush_line(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
    if (c == EOF) exit(1);
}

static int read_int(const char *prompt, int min, int max) {
    int v;
    while (1) {
        printf("%s", prompt);
        if (scanf("%d", &v) == 1 && v >= min && v <= max) { flush_line(); return v; }
        printf("  Gecersiz! %d ile %d arasinda bir sayi girin.\n", min, max);
        flush_line();
    }
}

static void read_refs(int ref[], int n) {
    while (1) {
        int ok = 1;
        printf("Sayfa dizisi (%d sayi, bosluk ile, 0-99): ", n);
        for (int i = 0; i < n; i++) {
            if (scanf("%d", &ref[i]) != 1 || ref[i] < 0 || ref[i] > 99) { ok = 0; break; }
        }
        flush_line();
        if (ok) return;
        printf("  Gecersiz! Tam %d adet 0-99 arasi sayi girin.\n", n);
    }
}

/* Secilen algoritmayi calistirir, tabloyu yazdirir, sayfa hatasi sayisini dondurur */
static int simulate(int algo, const char *name, const int ref[], int n, int f) {
    int frames[MAX_F], load[MAX_F], used[MAX_F];
    int hist[MAX_N][MAX_F], fault[MAX_N];
    int faults = 0;

    for (int k = 0; k < f; k++) frames[k] = -1;

    for (int i = 0; i < n; i++) {
        int hit = -1;
        for (int k = 0; k < f; k++) if (frames[k] == ref[i]) hit = k;

        if (hit >= 0) {                       /* sayfa bellekte: isabet */
            fault[i] = 0;
            used[hit] = i;
        } else {                              /* sayfa hatasi */
            fault[i] = 1; faults++;
            int victim = -1;
            for (int k = 0; k < f; k++) if (frames[k] == -1) { victim = k; break; }
            if (victim < 0) {                 /* bos cerceve yok: kurban sec */
                victim = 0;
                int best = 0, have = 0;
                for (int k = 0; k < f; k++) {
                    int score;
                    if (algo == FIFO)      score = -load[k];   /* en eski yuklenen */
                    else if (algo == LRU)  score = -used[k];   /* en az yakin zamanda kullanilan */
                    else {                                      /* en gec kullanilacak */
                        score = n + 1;
                        for (int j = i + 1; j < n; j++)
                            if (ref[j] == frames[k]) { score = j; break; }
                    }
                    if (!have || score > best) { best = score; victim = k; have = 1; }
                }
            }
            frames[victim] = ref[i];
            load[victim] = i;
            used[victim] = i;
        }
        for (int k = 0; k < f; k++) hist[i][k] = frames[k];
    }

    printf("\n--- %s ---\n", name);
    printf("Sayfa  ");
    for (int i = 0; i < n; i++) printf("%3d ", ref[i]);
    printf("\n");
    for (int k = 0; k < f; k++) {
        printf("Cerc.%d ", k + 1);
        for (int i = 0; i < n; i++) {
            if (hist[i][k] < 0) printf("  - ");
            else printf("%3d ", hist[i][k]);
        }
        printf("\n");
    }
    printf("Durum  ");
    for (int i = 0; i < n; i++) printf("%3s ", fault[i] ? "H" : "I");
    printf("\n");
    printf("Sayfa hatasi: %d | Isabet: %d | Hata orani: %%%.1f\n",
           faults, n - faults, 100.0 * faults / n);
    return faults;
}

int main(void) {
    int ref[MAX_N];

    printf("=== SAYFA DEGISTIRME SIMULATORU ===\n\n");
    int f = read_int("Cerceve (frame) sayisi (1-7): ", 1, MAX_F);
    int n = read_int("Referans sayisi (1-15)     : ", 1, MAX_N);
    read_refs(ref, n);

    int a = simulate(FIFO, "FIFO", ref, n, f);
    int b = simulate(LRU,  "LRU",  ref, n, f);
    int c = simulate(OPT,  "Optimal", ref, n, f);

    printf("\nOzet (H=hata, I=isabet) -> FIFO: %d | LRU: %d | Optimal: %d sayfa hatasi\n", a, b, c);
    return 0;
}
