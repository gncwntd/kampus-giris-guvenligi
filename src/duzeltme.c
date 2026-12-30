/* duzeltme.c - Hatali numara icin duzeltme onerisi */
#include "duzeltme.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Deneme numarasi denetimden geciyorsa adaylar dizisine ekler */
static void adayDene(const char *deneme, const char *aciklama,
                     const SayacTablosu *tablo, Aday *adaylar, int *adet)
{
    Ogrenci sonuc;
    Aday *a;

    numaraDenetle(deneme, &sonuc);
    if (sonuc.durum != GECERLI || *adet >= EN_FAZLA_ADAY)
        return;
    a = &adaylar[(*adet)++];
    strcpy(a->metin, deneme);
    strcpy(a->aciklama, aciklama);
    a->giris = tabloGirisSayisi(tablo, atoi(deneme));
}

/* qsort olcutu: once cok girisi olan, esitse kucuk numara */
static int adayKarsilastir(const void *p, const void *q)
{
    const Aday *a = p, *b = q;
    if (a->giris != b->giris)
        return b->giris - a->giris;
    return strcmp(a->metin, b->metin);
}

/* Her haneye 0-9 arasi butun rakamlari koyup dener */
static void tekRakamDene(const Ogrenci *ogr, const SayacTablosu *tablo,
                         Aday *adaylar, int *adet)
{
    char deneme[SATIR_UZUNLUGU], aciklama[64];
    int hane, rakam;

    for (hane = 0; hane < 8; hane++) {
        if (hane == 6)
            continue;                        /* tire isareti */
        strcpy(deneme, ogr->metin);
        for (rakam = 0; rakam <= 9; rakam++) {
            deneme[hane] = (char)('0' + rakam);
            sprintf(aciklama, "%d. rakam %c -> %d",
                    hane < 6 ? hane + 1 : 7, ogr->metin[hane], rakam);
            adayDene(deneme, aciklama, tablo, adaylar, adet);
        }
    }
}

/* Yan yana duran iki farkli rakamin yerini degistirip dener */
static void takasDene(const Ogrenci *ogr, const SayacTablosu *tablo,
                      Aday *adaylar, int *adet)
{
    char deneme[SATIR_UZUNLUGU], aciklama[64];
    int hane;

    for (hane = 0; hane < 5; hane++) {
        if (ogr->metin[hane] == ogr->metin[hane + 1])
            continue;
        strcpy(deneme, ogr->metin);
        deneme[hane]     = ogr->metin[hane + 1];
        deneme[hane + 1] = ogr->metin[hane];
        sprintf(aciklama, "%d. ve %d. rakam yer degismis", hane + 1, hane + 2);
        adayDene(deneme, aciklama, tablo, adaylar, adet);
    }
}

int adaylariBul(const Ogrenci *ogr, const SayacTablosu *tablo, Aday *adaylar)
{
    int adet = 0;
    tekRakamDene(ogr, tablo, adaylar, &adet);
    takasDene(ogr, tablo, adaylar, &adet);
    qsort(adaylar, adet, sizeof adaylar[0], adayKarsilastir);
    return adet;
}
