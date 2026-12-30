/* liste.c - Giris kayitlarinin listesi ve dosya islemleri */
#include "liste.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Listenin sonuna kayit ekler, yer kalmadiysa diziyi iki kat buyutur */
static int listeyeEkle(GirisListesi *liste, const Ogrenci *ogr)
{
    if (liste->adet == liste->kapasite) {
        int yeni = (liste->kapasite == 0) ? 32 : liste->kapasite * 2;
        Ogrenci *gecici = realloc(liste->kayit, yeni * sizeof *gecici);
        if (gecici == NULL)
            return 0;
        liste->kayit = gecici;
        liste->kapasite = yeni;
    }
    liste->kayit[liste->adet++] = *ogr;
    return 1;
}

void listeyiBosalt(GirisListesi *liste)
{
    free(liste->kayit);
    liste->kayit = NULL;
    liste->adet = liste->kapasite = 0;
    tabloBosalt(&liste->tablo);
}

/* Listedeki gecerli numaralari sayip hash tablosunu doldurur */
static int gecerlileriSay(GirisListesi *liste)
{
    int i;
    if (!tabloKur(&liste->tablo, liste->adet))
        return 0;
    for (i = 0; i < liste->adet; i++)
        if (liste->kayit[i].durum == GECERLI)      /* atoi tireye kadar okur */
            tabloSay(&liste->tablo, atoi(liste->kayit[i].metin));
    return 1;
}

/* Dosyadan bir satir okur, satira sigmayan kismi atlar */
static int satirOku(FILE *dosya, char *satir, int boyut)
{
    int c;
    if (fgets(satir, boyut, dosya) == NULL)
        return 0;
    if (strchr(satir, '\n') == NULL)
        while ((c = fgetc(dosya)) != '\n' && c != EOF)
            ;
    return 1;
}

/* Satirin basindaki ve sonundaki bosluklari temizler */
static char *kirp(char *satir)
{
    size_t son;
    if (strncmp(satir, "\xEF\xBB\xBF", 3) == 0)
        satir += 3;                          /* Not Defteri'nin UTF-8 imzasi */
    while (*satir == ' ' || *satir == '\t')
        satir++;
    son = strlen(satir);
    while (son > 0 && strchr(" \t\r\n", satir[son - 1]) != NULL)
        satir[--son] = '\0';
    return satir;
}

OkumaSonucu dosyayiOku(GirisListesi *liste)
{
    char satir[SATIR_UZUNLUGU], *numara;
    Ogrenci ogr;
    int bellekVar = 1;
    FILE *dosya = fopen(GIRIS_DOSYASI, "r");

    listeyiBosalt(liste);
    if (dosya == NULL)
        return DOSYA_ACILAMADI;

    while (bellekVar && satirOku(dosya, satir, sizeof satir)) {
        numara = kirp(satir);
        if (*numara == '\0')
            continue;                        /* bos satir */
        numaraDenetle(numara, &ogr);
        bellekVar = listeyeEkle(liste, &ogr);
    }
    fclose(dosya);

    if (!bellekVar || !gecerlileriSay(liste)) {
        listeyiBosalt(liste);
        return BELLEK_YETERSIZ;
    }
    return OKUMA_TAMAM;
}

int gecersizleriYaz(const GirisListesi *liste)
{
    int i, yazilan = 0;
    FILE *dosya = fopen(GECERSIZ_DOSYASI, "w");
    if (dosya == NULL)
        return -1;
    for (i = 0; i < liste->adet; i++)
        if (liste->kayit[i].durum != GECERLI) {
            fprintf(dosya, "%s\n", liste->kayit[i].metin);
            yazilan++;
        }
    fclose(dosya);
    return yazilan;
}

int girisDosyasiVarMi(void)
{
    FILE *dosya = fopen(GIRIS_DOSYASI, "r");
    if (dosya == NULL)
        return 0;
    fclose(dosya);
    return 1;
}

int rastgeleDosyaYaz(int adet)
{
    int i, h, x, r[6], c1, c2, c3;
    FILE *dosya = fopen(GIRIS_DOSYASI, "w");

    if (dosya == NULL)
        return 0;
    for (i = 0; i < adet; i++) {
        for (h = 0; h < 6; h++) {
            r[h] = rand() % 10;
            fprintf(dosya, "%d", r[h]);
        }
        x = denetimHesapla(r, &c1, &c2, &c3);
        if (rand() % 5 == 0)                 /* yaklasik 5'te 1'i hatali */
            x = (x + 1 + rand() % 9) % 10;
        fprintf(dosya, "-%d\n", x);
    }
    fclose(dosya);
    return 1;
}
