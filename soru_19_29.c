/* Soru 19.29 - Sade cozum
 * girisler.txt dosyasindaki numaralari okur,
 * gecersiz olanlari gecersiz.txt dosyasina yazar. */
#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    FILE *giris, *gecersiz;
    int a1, b1, a2, b2, a3, b3, x;      /* numaranin rakamlari */
    int c1, c2, c3;

    giris = fopen("girisler.txt", "r");
    if (giris == NULL) {
        printf("girisler.txt acilamadi!\n");
        return 1;
    }
    gecersiz = fopen("gecersiz.txt", "w");
    if (gecersiz == NULL) {
        printf("gecersiz.txt olusturulamadi!\n");
        fclose(giris);
        return 1;
    }

    /* %1d her seferinde tek bir rakam okur, '-' tireyi atlar */
    while (fscanf(giris, "%1d%1d%1d%1d%1d%1d-%1d",
                  &a1, &b1, &a2, &b2, &a3, &b3, &x) == 7) {
        c1 = a1 + b1;
        c2 = abs(a2 - b2);
        c3 = a3 * b3;
        if ((c1 + c2 + c3) % 10 != x)   /* kalan x'e esit degilse gecersiz */
            fprintf(gecersiz, "%d%d%d%d%d%d-%d\n", a1, b1, a2, b2, a3, b3, x);
    }

    fclose(giris);
    fclose(gecersiz);
    printf("Gecersiz numaralar gecersiz.txt dosyasina yazildi.\n");
    return 0;
}
