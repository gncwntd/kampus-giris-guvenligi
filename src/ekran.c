/* ekran.c - Konsol ekrani ve klavye yardimcilari */
#define _POSIX_C_SOURCE 199309L   /* Linux/Mac tarafinda nanosleep icin */

#include "ekran.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#ifdef _WIN32
#include <windows.h>
#ifndef ENABLE_VIRTUAL_TERMINAL_PROCESSING
#define ENABLE_VIRTUAL_TERMINAL_PROCESSING 0x0004   /* eski derleyiciler */
#endif
#endif

const char *KIRMIZI = "\033[1;31m";
const char *YESIL   = "\033[1;32m";
const char *SARI    = "\033[1;33m";
const char *MAVI    = "\033[1;36m";
const char *NORMAL  = "\033[0m";

static void renkleriKapat(void)
{
    KIRMIZI = YESIL = SARI = MAVI = NORMAL = "";
}

/* Windows konsolunda renkleri acar, acamazsa renksiz devam eder */
void ekraniHazirla(void)
{
#ifdef _WIN32
    HANDLE konsol = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mod = 0;
    if (!GetConsoleMode(konsol, &mod) ||
        !SetConsoleMode(konsol, mod | ENABLE_VIRTUAL_TERMINAL_PROCESSING))
        renkleriKapat();
#endif
    if (getenv("NO_COLOR") != NULL)
        renkleriKapat();
}

void bekle(int milisaniye)
{
#ifdef _WIN32
    fflush(stdout);
    Sleep(milisaniye);
#else
    struct timespec sure;
    fflush(stdout);
    sure.tv_sec  = milisaniye / 1000;
    sure.tv_nsec = (milisaniye % 1000) * 1000000L;
    nanosleep(&sure, NULL);
#endif
}

void baslikYaz(const char *baslik)
{
    printf("\n%s=== %s ===%s\n\n", MAVI, baslik, NORMAL);
}

void hataYaz(const char *dosya, const char *mesaj)
{
    printf("%s  HATA: %s%s%s%s\n", KIRMIZI, dosya, *dosya ? " " : "", mesaj, NORMAL);
}

void cubukCiz(const char *etiket, double deger, double enBuyuk,
                     const char *renk)
{
    int i, uzunluk = 0;
    if (enBuyuk > 0)
        uzunluk = (int)(deger / enBuyuk * GRAFIK_GENISLIGI + 0.5);
    printf("  %-18s |%s", etiket, renk);
    for (i = 0; i < uzunluk; i++)
        putchar('#');
    printf("%s", NORMAL);
    for (; i < GRAFIK_GENISLIGI; i++)
        putchar(' ');
    printf("| ");
}

int klavyedenOku(const char *soru, char *hedef, int boyut)
{
    size_t uzunluk;
    int c;

    printf("%s", soru);
    fflush(stdout);
    if (fgets(hedef, boyut, stdin) == NULL)
        return 0;
    uzunluk = strcspn(hedef, "\r\n");
    if (hedef[uzunluk] == '\0')              /* satir sigmadi: kalanini at */
        while ((c = getchar()) != '\n' && c != EOF)
            ;
    hedef[uzunluk] = '\0';
    return 1;
}
