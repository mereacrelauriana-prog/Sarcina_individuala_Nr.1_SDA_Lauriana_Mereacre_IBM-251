#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINIE 1024
#define MAX_TRANZACTII 100005

typedef struct {
    char data[12];
    char id[25];
    char nume[100];
    char categorie[100];
    char subcategorie[100];
    float pret;
    int cantitate;
    char tara[100];
    char oras[100];
    float venit;
    int luna_extrasa;
}
Tranzactie;

typedef struct {
    char nume[150];
    float total;
}
Agregat;


int cmp_nume_produs(const void *a, const void *b) {
    return strcmp(((Tranzactie*)a)->nume, ((Tranzactie*)b)->nume);
}

int cmp_categorie(const void *a, const void *b) {
    return strcmp(((Tranzactie*)a)->categorie, ((Tranzactie*)b)->categorie);
}

int cmp_tara_oras(const void *a, const void *b) {
    Tranzactie *t1 = (Tranzactie*)a;
    Tranzactie *t2 = (Tranzactie*)b;
    int res = strcmp(t1->tara, t2->tara);
    if (res == 0) return strcmp(t1->oras, t2->oras);
    return res;
}

int cmp_subcat_luna(const void *a, const void *b) {
    Tranzactie *t1 = (Tranzactie*)a;
    Tranzactie *t2 = (Tranzactie*)b;
    int res = strcmp(t1->subcategorie, t2->subcategorie);
    if (res == 0) return t1->luna_extrasa - t2->luna_extrasa;
    return res;
}

int cmp_agregat_desc(const void *a, const void *b) {
    float diff = ((Agregat*)b)->total - ((Agregat*)a)->total;
    return (diff > 0) - (diff < 0);
}


void venit_lunar(Tranzactie *t, int n) {
    float luni[13] = {0};
    for (int i = 0; i < n; i++) {
        if (t[i].luna_extrasa >= 1 && t[i].luna_extrasa <= 12)
            luni[t[i].luna_extrasa] += t[i].venit;
    }
    printf("\n 1. Venit Total pe Luni \n");
    for (int i = 1; i <= 12; i++) printf("Luna %02d: %.2f\n", i, luni[i]);
}

void top_5_produse(Tranzactie *t, int n) {
    qsort(t, n, sizeof(Tranzactie), cmp_nume_produs);
    Agregat *ag = malloc(n * sizeof(Agregat));
    int m = 0;
    for (int i = 0; i < n; i++) {
        if (i > 0 && strcmp(t[i].nume, t[i-1].nume) == 0) {
            ag[m-1].total += t[i].venit;
        } else {
            strcpy(ag[m].nume, t[i].nume);
            ag[m].total = t[i].venit;
            m++;
        }
    }
    qsort(ag, m, sizeof(Agregat), cmp_agregat_desc);
    printf("\n 2. Top 5 Produse \n");
    for (int i = 0; i < 5 && i < m; i++) printf("%d. %s: %.2f\n", i+1, ag[i].nume, ag[i].total);
    free(ag);
}

void vanzari_categorii(Tranzactie *t, int n) {
    qsort(t, n, sizeof(Tranzactie), cmp_categorie);
    printf("\n 3. Vanzari pe Categorii \n");
    float suma = 0;
    for (int i = 0; i < n; i++) {
        suma += t[i].venit;
        if (i == n - 1 || strcmp(t[i].categorie, t[i+1].categorie) != 0) {
            printf("%-20s: %.2f\n", t[i].categorie, suma);
            suma = 0;
        }
    }
}

void top_oras_tara(Tranzactie *t, int n) {
    qsort(t, n, sizeof(Tranzactie), cmp_tara_oras);
    printf("\n 4. Top Oras per Tara \n");
    char tara_curenta[100] = "";
    char oras_top[100] = "";
    float max_venit = -1, curent_oras_venit = 0;

    for (int i = 0; i < n; i++) {
        curent_oras_venit += t[i].venit;
        if (i == n - 1 || strcmp(t[i].oras, t[i+1].oras) != 0 || strcmp(t[i].tara, t[i+1].tara) != 0) {
            if (strcmp(t[i].tara, tara_curenta) != 0) {
                if (tara_curenta[0] != '\0') printf("%s: %s (%.2f)\n", tara_curenta, oras_top, max_venit);
                strcpy(tara_curenta, t[i].tara);
                max_venit = -1;
            }
            if (curent_oras_venit > max_venit) {
                max_venit = curent_oras_venit;
                strcpy(oras_top, t[i].oras);
            }
            curent_oras_venit = 0;
        }
    }
    printf("%s: %s (%.2f)\n", tara_curenta, oras_top, max_venit);
}

void tendinte_subcat(Tranzactie *t, int n) {
    qsort(t, n, sizeof(Tranzactie), cmp_subcat_luna);
    printf("\n 5. Tendinte Subcategorii \n");
    float suma = 0;
    for (int i = 0; i < n; i++) {
        suma += t[i].venit;
        if (i == n - 1 || t[i].luna_extrasa != t[i+1].luna_extrasa || strcmp(t[i].subcategorie, t[i+1].subcategorie) != 0) {
            printf("Subcategorie: %-15s | Luna: %02d | Venit: %.2f\n", t[i].subcategorie, t[i].luna_extrasa, suma);
            suma = 0;
        }
    }
}

int main() {
    FILE *f = fopen("sales.csv", "r");
    if (!f) { printf("Eroare: sales.csv nu a fost gasit!\n"); return 1; }

    Tranzactie *t = malloc(MAX_TRANZACTII * sizeof(Tranzactie));
    if (!t) return 1;

    char linie[MAX_LINIE];
    int n = 0;

    fgets(linie, MAX_LINIE, f);
    while (fgets(linie, MAX_LINIE, f) && n < MAX_TRANZACTII) {
        char *token = strtok(linie, ",");
        if (token) {
            strcpy(t[n].data, token);
            int y, m, d;
            if(sscanf(token, "%d-%d-%d", &y, &m, &d) == 3) t[n].luna_extrasa = m;
        }
        if ((token = strtok(NULL, ","))) strcpy(t[n].id, token);
        if ((token = strtok(NULL, ","))) strcpy(t[n].nume, token);
        if ((token = strtok(NULL, ","))) strcpy(t[n].categorie, token);
        if ((token = strtok(NULL, ","))) strcpy(t[n].subcategorie, token);
        if ((token = strtok(NULL, ","))) t[n].pret = atof(token);
        if ((token = strtok(NULL, ","))) t[n].cantitate = atoi(token);
        if ((token = strtok(NULL, ","))) strcpy(t[n].tara, token);
        if ((token = strtok(NULL, "\n\r"))) strcpy(t[n].oras, token);

        t[n].venit = t[n].pret * t[n].cantitate;
        n++;
    }
    fclose(f);

    int optiune;
    do {
        printf("\n   MENIUL ANALIZA VANZARI    \n");
        printf("1. Venit total pe luni\n");
        printf("2. Top 5 produse (dupa venit)\n");
        printf("3. Distributie pe categorii\n");
        printf("4. Cel mai bun oras per/tara\n");
        printf("5. Tendinte lunare subcategorii\n");
        printf("0. Iesire\n");
        printf("Alegeti: ");
        if (scanf("%d", &optiune) != 1) break;
        switch(optiune) {
            case 1: venit_lunar(t, n); break;
            case 2: top_5_produse(t, n); break;
            case 3: vanzari_categorii(t, n); break;
            case 4: top_oras_tara(t, n); break;
            case 5: tendinte_subcat(t, n); break;
        }
    } while (optiune != 0);

    free(t);
    return 0;
}
