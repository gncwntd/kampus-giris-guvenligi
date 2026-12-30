/*
 * ============================================================================
 *  KAMPUS GIRIS GUVENLIK SISTEMI
 *  Algoritmalara Giris - Donem Projesi (Kitap sorusu 19.29, Dosyalar)
 * ----------------------------------------------------------------------------
 *  Ogrenci numarasi a1b1a2b2a3b3-x bicimindedir. Ornek: 104629-1
 *      c1 = a1 + b1      c2 = |a2 - b2|      c3 = a3 * b3
 *      (c1 + c2 + c3) % 10 == x  ise numara GECERLIDIR.
 *
 *  Program girisler.txt dosyasini okur, gecersiz numaralari gecersiz.txt
 *  dosyasina yazar. Buna ek olarak turnike simulasyonu, duzeltme onerisi,
 *  istatistik, Damm algoritmasiyla karsilastirmali guvenlik testi ve
 *  HTML rapor ozellikleri vardir.
 *
 *  Not: Her derleyicide sorunsuz gorunmesi icin Turkce karakter
 *  kullanilmamistir.
 *  Derleme: gcc kampus_giris.c -o kampus_giris
 * ============================================================================
 */
#define _POSIX_C_SOURCE 199309L   /* Linux/Mac tarafinda nanosleep icin */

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

/* ------------------------------ SABITLER --------------------------------- */
#define GIRIS_DOSYASI    "girisler.txt"
#define GECERSIZ_DOSYASI "gecersiz.txt"
#define RAPOR_DOSYASI    "rapor.html"
#define SATIR_UZUNLUGU   64        /* bir satirdan saklanan en fazla karakter */
#define NUMARA_SAYISI    1000000   /* 000000 - 999999 arasi olasi numaralar  */
#define GRAFIK_GENISLIGI 40        /* cubuk grafiklerin en fazla uzunlugu    */
#define EN_COK_LISTESI   5         /* istatistikte gosterilen ogrenci sayisi */
#define EN_FAZLA_ADAY    128       /* duzeltme onerisinde tutulan aday       */

/* ------------------------------ VERI YAPILARI ---------------------------- */

/* Bir kaydin denetim sonucunda alabilecegi durumlar */
typedef enum { GECERLI, YANLIS_DENETIM, BOZUK_BICIM } Durum;

/* Tek bir ogrenci girisi */
typedef struct {
    char  metin[SATIR_UZUNLUGU];   /* dosyadan okunan satir              */
    int   rakam[6];                /* a1, b1, a2, b2, a3, b3             */
    int   x;                       /* numarada yazan denetim rakami      */
    int   c1, c2, c3;              /* ara sonuclar                       */
    int   beklenen;                /* olmasi gereken denetim rakami      */
    Durum durum;                   /* denetimin sonucu                   */
} Ogrenci;

/* Hash tablosunun bir hucresi: numara ve kac kez giris yaptigi */
typedef struct {
    int no;                        /* 6 basamakli numara                 */
    int adet;                      /* giris sayisi, 0 ise hucre bostur   */
} Hucre;

/* Acik adreslemeli hash tablosu: gecerli bir numaranin giris sayisi,
 * tum listeyi taramadan ortalama O(1) surede bulunur. */
typedef struct {
    Hucre *hucre;
    unsigned boyut;                /* her zaman 2'nin kuvveti            */
    unsigned dolu;                 /* farkli ogrenci sayisi              */
} SayacTablosu;

/* Dosyadaki tum girisler: N onceden bilinmedigi icin buyuyebilen dizi */
typedef struct {
    Ogrenci *kayit;                /* dinamik dizinin baslangic adresi   */
    int adet;                      /* dizideki kayit sayisi              */
    int kapasite;                  /* ayrilmis yer sayisi                */
    SayacTablosu tablo;            /* gecerli numaralarin giris sayilari */
} GirisListesi;

/* Tum girislerin ozeti */
typedef struct {
    int toplam, gecerli, yanlis, bozuk;
} Istatistik;

/* Hatali bir numara icin duzeltme adayi */
typedef struct {
    char metin[9];                 /* onerilen numara                    */
    char aciklama[64];             /* hangi hata varsayildi              */
    int  giris;                    /* onerilen numaranin giris sayisi    */
} Aday;

/* Denetim yontemi: 6 rakam alir, denetim rakamini dondurur.
 * Fonksiyon pointer'i sayesinde ayni test her yonteme uygulanir. */
typedef int (*DenetimYontemi)(const int *rakam);

/* Bir yontemin guvenlik testi sonucu (yuzde olarak) */
typedef struct {
    double tekRakam[6];            /* her hane icin yakalama orani       */
    double takas[5];               /* komsu iki hane yer degistirirse    */
    double tekOrtalama, takasOrtalama;
} SinamaSonucu;

/* ------------------------------ EKRAN ISLEMLERI -------------------------- */

/* Renk kodlari. Ekran renk desteklemiyorsa renkleriKapat() bosaltir. */
static const char *KIRMIZI = "\033[1;31m";
static const char *YESIL   = "\033[1;32m";
static const char *SARI    = "\033[1;33m";
static const char *MAVI    = "\033[1;36m";
static const char *NORMAL  = "\033[0m";

static void renkleriKapat(void)
{
    KIRMIZI = YESIL = SARI = MAVI = NORMAL = "";
}

/* Windows konsolunda renkleri acar, acamazsa renksiz devam eder */
static void ekraniHazirla(void)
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

/* Programi verilen milisaniye kadar bekletir (simulasyon icin) */
static void bekle(int milisaniye)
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

static void baslikYaz(const char *baslik)
{
    printf("\n%s=== %s ===%s\n\n", MAVI, baslik, NORMAL);
}

/* Yatay cubuk grafigin tek satirini cizer */
static void cubukCiz(const char *etiket, double deger, double enBuyuk,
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

/* Klavyeden bir satir okur. Girdi bittiyse 0 dondurur. */
static int klavyedenOku(const char *soru, char *hedef, int boyut)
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

/* ------------------------------ DENETIM (SORU 19.29) --------------------- */

/* Alti rakamdan denetim rakamini hesaplar.
 * Ara sonuclari cagirana pointer ile geri verir. */
static int denetimHesapla(const int *r, int *c1, int *c2, int *c3)
{
    *c1 = r[0] + r[1];             /* a1 + b1   */
    *c2 = abs(r[2] - r[3]);        /* |a2 - b2| */
    *c3 = r[4] * r[5];             /* a3 * b3   */
    return (*c1 + *c2 + *c3) % 10;
}

/* Metin tam olarak "dddddd-d" biciminde mi? (d: rakam) */
static int bicimDogruMu(const char *metin)
{
    int i;
    if (strlen(metin) != 8 || metin[6] != '-')
        return 0;
    for (i = 0; i < 8; i++)
        if (i != 6 && (metin[i] < '0' || metin[i] > '9'))
            return 0;
    return 1;
}

/* Metni cozer, denetler ve sonucu ogr ile gosterilen yapiya yazar */
static void numaraDenetle(const char *metin, Ogrenci *ogr)
{
    int i;

    memset(ogr, 0, sizeof *ogr);
    strncpy(ogr->metin, metin, SATIR_UZUNLUGU - 1);

    if (!bicimDogruMu(metin)) {
        ogr->durum = BOZUK_BICIM;
        return;
    }
    for (i = 0; i < 6; i++)
        ogr->rakam[i] = metin[i] - '0';      /* karakteri sayiya cevir */
    ogr->x = metin[7] - '0';

    ogr->beklenen = denetimHesapla(ogr->rakam, &ogr->c1, &ogr->c2, &ogr->c3);
    ogr->durum = (ogr->beklenen == ogr->x) ? GECERLI : YANLIS_DENETIM;
}

/* ------------------------------ HASH TABLOSU ----------------------------- */

/* Numaranin bulundugu ya da eklenecegi hucreyi dondurur (dogrusal arama).
 * Tablo en cok yari dolu oldugundan dongu mutlaka bos hucrede biter. */
static Hucre *hucreBul(const SayacTablosu *t, int no)
{
    unsigned h = (unsigned)no * 2654435761u; /* carpimsal hash (Knuth) */
    h ^= h >> 16;
    while (t->hucre[h & (t->boyut - 1)].adet != 0 &&
           t->hucre[h & (t->boyut - 1)].no != no)
        h++;
    return &t->hucre[h & (t->boyut - 1)];
}

/* Gecerli numaranin kac kez giris yaptigini dondurur */
static int girisSayisi(const SayacTablosu *t, int no)
{
    return t->hucre == NULL ? 0 : hucreBul(t, no)->adet;
}

/* ------------------------------ LISTE VE DOSYA --------------------------- */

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

static void listeyiBosalt(GirisListesi *liste)
{
    free(liste->kayit);
    liste->kayit = NULL;
    liste->adet = liste->kapasite = 0;
    free(liste->tablo.hucre);
    memset(&liste->tablo, 0, sizeof liste->tablo);
}

/* Listedeki gecerli numaralari sayip hash tablosunu kurar */
static int tabloyuKur(GirisListesi *liste)
{
    SayacTablosu *t = &liste->tablo;
    int i;

    t->boyut = 16;
    while (t->boyut < 2u * (unsigned)liste->adet)
        t->boyut *= 2;                       /* doluluk en fazla %50 */
    t->hucre = calloc(t->boyut, sizeof *t->hucre);
    if (t->hucre == NULL)
        return 0;
    for (i = 0; i < liste->adet; i++)
        if (liste->kayit[i].durum == GECERLI) {
            int no = atoi(liste->kayit[i].metin);   /* tireye kadar okur */
            Hucre *h = hucreBul(t, no);
            if (h->adet++ == 0) {
                h->no = no;
                t->dolu++;
            }
        }
    return 1;
}

/* girisler.txt dosyasini satir satir okuyup listeye doldurur.
 * Basariliysa 1, dosya acilamazsa veya bellek yetmezse 0 dondurur. */
static int dosyayiOku(GirisListesi *liste)
{
    char satir[SATIR_UZUNLUGU], *bas;
    size_t son;
    int c, ilkSatir = 1;
    Ogrenci ogr;
    FILE *dosya = fopen(GIRIS_DOSYASI, "r");

    listeyiBosalt(liste);
    if (dosya == NULL) {
        printf("%s  HATA: %s acilamadi. Program ile ayni klasorde olmali.%s\n"
               "  (Menuden 7'yi secerek ornek veri uretebilirsiniz.)\n",
               KIRMIZI, GIRIS_DOSYASI, NORMAL);
        return 0;
    }
    while (fgets(satir, sizeof satir, dosya) != NULL) {
        if (strchr(satir, '\n') == NULL)     /* cok uzun satirin kalanini at */
            while ((c = fgetc(dosya)) != '\n' && c != EOF)
                ;
        bas = satir;
        if (ilkSatir && strncmp(bas, "\xEF\xBB\xBF", 3) == 0)
            bas += 3;                        /* Not Defteri'nin UTF-8 imzasi */
        ilkSatir = 0;
        while (*bas == ' ' || *bas == '\t')  /* bastaki bosluklari gec */
            bas++;
        son = strlen(bas);                   /* sondaki bosluklari sil */
        while (son > 0 && strchr(" \t\r\n", bas[son - 1]) != NULL)
            bas[--son] = '\0';
        if (*bas == '\0')
            continue;                        /* bos satir */

        numaraDenetle(bas, &ogr);
        if (!listeyeEkle(liste, &ogr)) {
            printf("%s  HATA: Bellek yetersiz.%s\n", KIRMIZI, NORMAL);
            fclose(dosya);
            listeyiBosalt(liste);
            return 0;
        }
    }
    fclose(dosya);
    if (!tabloyuKur(liste)) {
        printf("%s  HATA: Bellek yetersiz.%s\n", KIRMIZI, NORMAL);
        listeyiBosalt(liste);
        return 0;
    }
    return 1;
}

/* Gecersiz numaralari gecersiz.txt dosyasina yazar.
 * Yazilan adedi, dosya acilamazsa -1 dondurur. */
static int gecersizleriYaz(const GirisListesi *liste)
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

/* ------------------------------ 1) DOSYA DENETIMI ------------------------ */

static void dosyaDenetimi(GirisListesi *liste)
{
    int i, yazilan;

    baslikYaz("DOSYA DENETIMI (SORU 19.29)");
    if (!dosyayiOku(liste))
        return;
    yazilan = gecersizleriYaz(liste);
    if (yazilan < 0) {
        printf("%s  HATA: %s yazilamadi.%s\n", KIRMIZI, GECERSIZ_DOSYASI, NORMAL);
        return;
    }

    printf("  %-6s %-14s %s\n", "SIRA", "NUMARA", "NEDEN GECERSIZ");
    printf("  --------------------------------------------------\n");
    for (i = 0; i < liste->adet; i++) {
        const Ogrenci *o = &liste->kayit[i];
        if (o->durum == YANLIS_DENETIM)
            printf("  %-6d %s%-14s%s denetim rakami %d olmali, %d yazilmis\n",
                   i + 1, KIRMIZI, o->metin, NORMAL, o->beklenen, o->x);
        else if (o->durum == BOZUK_BICIM)
            printf("  %-6d %s%-14s%s bicim hatali (dddddd-d olmali)\n",
                   i + 1, SARI, o->metin, NORMAL);
    }
    printf("\n  Okunan: %d   %sGecerli: %d%s   %sGecersiz: %d%s\n",
           liste->adet, YESIL, liste->adet - yazilan, NORMAL,
           KIRMIZI, yazilan, NORMAL);
    printf("  Gecersiz numaralar %s dosyasina yazildi.\n", GECERSIZ_DOSYASI);
}

/* ------------------------------ 2) TEK NUMARA INCELEME ------------------- */

/* Deneme numarasi denetimden geciyorsa adaylar dizisine ekler */
static void adayDene(const char *deneme, const char *aciklama,
                     const GirisListesi *liste, Aday *adaylar, int *adet)
{
    Ogrenci sonuc;
    Aday *a;

    numaraDenetle(deneme, &sonuc);
    if (sonuc.durum != GECERLI || *adet >= EN_FAZLA_ADAY)
        return;
    a = &adaylar[(*adet)++];
    strcpy(a->metin, deneme);
    strcpy(a->aciklama, aciklama);
    a->giris = girisSayisi(&liste->tablo, atoi(deneme));
}

/* qsort olcutu: once cok girisi olan, esitse kucuk numara */
static int adayKarsilastir(const void *p, const void *q)
{
    const Aday *a = p, *b = q;
    if (a->giris != b->giris)
        return b->giris - a->giris;
    return strcmp(a->metin, b->metin);
}

/* Hatali numarayi iki yaygin yazim hatasina gore duzeltmeye calisir:
 *   1) tek rakam yanlis yazilmis,   2) komsu iki rakam yer degistirmis.
 * Kampuste zaten girisi olan adaylar en uste gelir. */
static void duzeltmeOner(const Ogrenci *ogr, const GirisListesi *liste)
{
    Aday adaylar[EN_FAZLA_ADAY];
    char deneme[SATIR_UZUNLUGU], aciklama[64];
    int hane, rakam, i, adet = 0;

    for (hane = 0; hane < 8; hane++) {
        if (hane == 6)
            continue;                        /* tire isareti */
        strcpy(deneme, ogr->metin);
        for (rakam = 0; rakam <= 9; rakam++) {
            deneme[hane] = (char)('0' + rakam);
            sprintf(aciklama, "%d. rakam %c -> %d",
                    hane < 6 ? hane + 1 : 7, ogr->metin[hane], rakam);
            adayDene(deneme, aciklama, liste, adaylar, &adet);
        }
    }
    for (hane = 0; hane < 5; hane++) {
        if (ogr->metin[hane] == ogr->metin[hane + 1])
            continue;
        strcpy(deneme, ogr->metin);
        deneme[hane]     = ogr->metin[hane + 1];
        deneme[hane + 1] = ogr->metin[hane];
        sprintf(aciklama, "%d. ve %d. rakam yer degismis", hane + 1, hane + 2);
        adayDene(deneme, aciklama, liste, adaylar, &adet);
    }
    qsort(adaylar, adet, sizeof adaylar[0], adayKarsilastir);

    printf("\n  Dogru numara sunlardan biri olabilir (%d aday):\n", adet);
    for (i = 0; i < adet; i++) {
        printf("    %s%s%s  %-28s", YESIL, adaylar[i].metin, NORMAL,
               adaylar[i].aciklama);
        if (adaylar[i].giris > 0)
            printf("%s<== GUCLU ADAY: %d girisi var%s",
                   SARI, adaylar[i].giris, NORMAL);
        printf("\n");
    }
}

static void tekNumaraIncele(const GirisListesi *liste)
{
    char metin[SATIR_UZUNLUGU];
    Ogrenci o;
    const int *r = o.rakam;                  /* rakamlara kisa yoldan eris */

    baslikYaz("NUMARA INCELEME VE DUZELTME ONERISI");
    if (!klavyedenOku("  Ogrenci numarasi (ornek 104629-1): ", metin, sizeof metin))
        return;
    numaraDenetle(metin, &o);
    if (o.durum == BOZUK_BICIM) {
        printf("%s  Bicim hatali: 6 rakam, tire ve 1 rakam olmali.%s\n",
               SARI, NORMAL);
        return;
    }
    printf("\n  c1 = a1 + b1   = %d + %d   = %d\n", r[0], r[1], o.c1);
    printf("  c2 = |a2 - b2| = |%d - %d| = %d\n", r[2], r[3], o.c2);
    printf("  c3 = a3 * b3   = %d * %d   = %d\n", r[4], r[5], o.c3);
    printf("  Toplam = %d,  %d %% 10 = %d,  x = %d\n",
           o.c1 + o.c2 + o.c3, o.c1 + o.c2 + o.c3, o.beklenen, o.x);
    if (o.durum == GECERLI) {
        printf("\n  %sSONUC: GECERLI%s\n", YESIL, NORMAL);
    } else {
        printf("\n  %sSONUC: GECERSIZ%s\n", KIRMIZI, NORMAL);
        duzeltmeOner(&o, liste);
    }
}

/* ------------------------------ 3) TURNIKE SIMULASYONU ------------------- */

static void turnikeSimulasyonu(const GirisListesi *liste)
{
    char yanit[16];
    int i, j, adet, gecen = 0, engellenen = 0;

    baslikYaz("CANLI TURNIKE SIMULASYONU");
    if (liste->adet == 0) {
        printf("  Gosterilecek kayit yok.\n");
        return;
    }
    printf("  Dosyada %d kayit var. ", liste->adet);
    if (!klavyedenOku("Kac tanesi oynatilsin? (Enter = 15): ", yanit, sizeof yanit))
        return;
    adet = atoi(yanit);
    if (adet <= 0)
        adet = 15;
    if (adet > liste->adet)
        adet = liste->adet;

    printf("\n");
    for (i = 0; i < adet; i++) {
        const Ogrenci *o = &liste->kayit[i];
        printf("  Kart okunuyor %-12.12s ", o->metin);
        for (j = 0; j < 3; j++) {
            putchar('.');
            bekle(100);
        }
        if (o->durum == GECERLI) {
            printf(" %s[====    ====]  GECTI%s\n", YESIL, NORMAL);
            gecen++;
        } else {
            printf(" %s[=====XX=====]  ENGELLENDI%s\n", KIRMIZI, NORMAL);
            engellenen++;
        }
        bekle(120);
    }
    printf("\n  Gecen: %s%d%s   Engellenen: %s%d%s\n",
           YESIL, gecen, NORMAL, KIRMIZI, engellenen, NORMAL);
}

/* ------------------------------ 4) ISTATISTIK ---------------------------- */

static void istatistikHesapla(const GirisListesi *liste, Istatistik *ist)
{
    int i;
    memset(ist, 0, sizeof *ist);
    ist->toplam = liste->adet;
    for (i = 0; i < liste->adet; i++)
        switch (liste->kayit[i].durum) {
            case GECERLI:        ist->gecerli++; break;
            case YANLIS_DENETIM: ist->yanlis++;  break;
            case BOZUK_BICIM:    ist->bozuk++;   break;
        }
}

/* qsort olcutu: giris sayisi buyuk olan once, esitse kucuk numara */
static int hucreKarsilastir(const void *p, const void *q)
{
    const Hucre *a = p, *b = q;
    if (a->adet != b->adet)
        return b->adet - a->adet;
    return a->no - b->no;
}

/* En cok giris yapanlari listeler. Hash tablosunun kendisi bozulmasin
 * diye dolu hucreler ayri bir diziye kopyalanip orada siralanir. */
static void enCokGirenler(const SayacTablosu *t)
{
    Hucre *dizi;
    unsigned i, n = 0;

    if (t->dolu == 0 || (dizi = malloc(t->dolu * sizeof *dizi)) == NULL)
        return;
    for (i = 0; i < t->boyut; i++)
        if (t->hucre[i].adet > 0)
            dizi[n++] = t->hucre[i];
    qsort(dizi, n, sizeof *dizi, hucreKarsilastir);

    printf("\n  En cok giris yapanlar\n");
    for (i = 0; i < n && i < EN_COK_LISTESI; i++) {
        char etiket[16];
        sprintf(etiket, "%u. %06d", i + 1, dizi[i].no);
        cubukCiz(etiket, dizi[i].adet, dizi[0].adet, MAVI);
        printf("%d giris\n", dizi[i].adet);
    }
    free(dizi);
}

static double yuzde(int parca, int butun)
{
    return butun > 0 ? 100.0 * parca / butun : 0.0;
}

static void istatistikGoster(const GirisListesi *liste)
{
    Istatistik s;

    baslikYaz("GIRIS ISTATISTIKLERI");
    if (liste->adet == 0) {
        printf("  Gosterilecek kayit yok.\n");
        return;
    }
    istatistikHesapla(liste, &s);
    cubukCiz("Gecerli", s.gecerli, s.toplam, YESIL);
    printf("%d (%%%.1f)\n", s.gecerli, yuzde(s.gecerli, s.toplam));
    cubukCiz("Yanlis denetim", s.yanlis, s.toplam, KIRMIZI);
    printf("%d (%%%.1f)\n", s.yanlis, yuzde(s.yanlis, s.toplam));
    cubukCiz("Bozuk bicim", s.bozuk, s.toplam, SARI);
    printf("%d (%%%.1f)\n", s.bozuk, yuzde(s.bozuk, s.toplam));

    printf("\n  Toplam giris denemesi  : %d\n", s.toplam);
    printf("  Farkli gecerli ogrenci : %u\n", liste->tablo.dolu);
    enCokGirenler(&liste->tablo);
}

/* ------------------------------ 5) GUVENLIK TESTI ------------------------ */

/* Yontem 1: kitaptaki 19.29 yontemi */
static int yontem1929(const int *r)
{
    int c1, c2, c3;
    return denetimHesapla(r, &c1, &c2, &c3);
}

/* Yontem 2: Damm algoritmasi (H. Michael Damm, 2004).
 * Her adimda tablo[ara][rakam] degerine gecilir, son deger denetim rakamidir.
 * Tablo ozel secildigi icin tek rakam ve komsu takas hatalarini kacirmaz. */
static int yontemDamm(const int *r)
{
    static const int tablo[10][10] = {
        {0,3,1,7,5,9,8,6,4,2}, {7,0,9,2,1,5,4,8,6,3},
        {4,2,0,6,8,7,1,3,5,9}, {1,7,5,0,9,8,3,4,2,6},
        {6,1,2,3,0,4,5,9,7,8}, {3,6,7,4,2,0,9,5,8,1},
        {5,8,6,9,7,2,0,1,3,4}, {8,9,4,5,3,6,2,0,1,7},
        {9,4,3,8,6,1,7,2,0,5}, {2,5,8,1,4,3,6,7,9,0}
    };
    int i, ara = 0;
    for (i = 0; i < 6; i++)
        ara = tablo[ara][r[i]];
    return ara;
}

static void yerDegistir(int *a, int *b)
{
    int gecici = *a;
    *a = *b;
    *b = gecici;
}

/* Verilen yontemi 1.000.000 numaranin tamaminda sinar:
 *   a) her haneyi diger 9 rakamla degistirir,
 *   b) yan yana iki farkli rakamin yerini degistirir
 * ve denetim rakaminin bu hatalari yakalama oranini olcer. */
static void yontemiSina(DenetimYontemi yontem, SinamaSonucu *s)
{
    long tekHata[6] = {0}, tekYakalanan[6] = {0};
    long takasHata[5] = {0}, takasYakalanan[5] = {0};
    long hata = 0, yakalanan = 0;
    int r[6], no, kalan, h, yeni, eski, dogru;

    for (no = 0; no < NUMARA_SAYISI; no++) {
        for (kalan = no, h = 5; h >= 0; h--, kalan /= 10)
            r[h] = kalan % 10;               /* sayiyi rakamlarina ayir */
        dogru = yontem(r);

        for (h = 0; h < 6; h++) {            /* a) tek rakam hatasi */
            eski = r[h];
            for (yeni = 0; yeni <= 9; yeni++) {
                if (yeni == eski)
                    continue;
                r[h] = yeni;
                tekHata[h]++;
                tekYakalanan[h] += (yontem(r) != dogru);
            }
            r[h] = eski;
        }
        for (h = 0; h < 5; h++) {            /* b) komsu rakam takasi */
            if (r[h] == r[h + 1])
                continue;
            yerDegistir(&r[h], &r[h + 1]);
            takasHata[h]++;
            takasYakalanan[h] += (yontem(r) != dogru);
            yerDegistir(&r[h], &r[h + 1]);   /* eski haline getir */
        }
    }

    for (h = 0; h < 6; h++) {
        s->tekRakam[h] = 100.0 * tekYakalanan[h] / tekHata[h];
        hata += tekHata[h];
        yakalanan += tekYakalanan[h];
    }
    s->tekOrtalama = 100.0 * yakalanan / hata;
    for (hata = yakalanan = 0, h = 0; h < 5; h++) {
        s->takas[h] = 100.0 * takasYakalanan[h] / takasHata[h];
        hata += takasHata[h];
        yakalanan += takasYakalanan[h];
    }
    s->takasOrtalama = 100.0 * yakalanan / hata;
}

static void sinamaSatiri(const char *etiket, double kitap, double damm)
{
    char a[16], b[16];
    sprintf(a, "%%%.1f", kitap);
    sprintf(b, "%%%.1f", damm);
    cubukCiz(etiket, kitap, 100, kitap > 95 ? YESIL : SARI);
    printf("%6s   %6s\n", a, b);             /* sutunlar saga hizali */
}

/* Kitaptaki yontemi Damm algoritmasiyla ayni test altinda karsilastirir */
static void guvenlikTesti(void)
{
    static const char *haneAdi[6] =
        { "a1 yanlis", "b1 yanlis", "a2 yanlis", "b2 yanlis", "a3 yanlis", "b3 yanlis" };
    static const char *ciftAdi[5] =
        { "a1 <-> b1", "b1 <-> a2", "a2 <-> b2", "b2 <-> a3", "a3 <-> b3" };
    SinamaSonucu kitap, damm;
    int h;

    baslikYaz("YONTEMIN GUVENLIK TESTI");
    printf("  1.000.000 numara, iki yontemle deneniyor...\n\n");
    fflush(stdout);
    yontemiSina(yontem1929, &kitap);
    yontemiSina(yontemDamm, &damm);

    printf("  Hatalarin yakalanma orani %*s 19.29     Damm\n",
           GRAFIK_GENISLIGI - 5, "");
    printf("  a) Tek rakam yanlis yazilirsa\n");
    for (h = 0; h < 6; h++)
        sinamaSatiri(haneAdi[h], kitap.tekRakam[h], damm.tekRakam[h]);
    sinamaSatiri("ORTALAMA", kitap.tekOrtalama, damm.tekOrtalama);

    printf("\n  b) Yan yana iki rakam yer degistirirse\n");
    for (h = 0; h < 5; h++)
        sinamaSatiri(ciftAdi[h], kitap.takas[h], damm.takas[h]);
    sinamaSatiri("ORTALAMA", kitap.takasOrtalama, damm.takasOrtalama);

    printf("\n  %sSONUC:%s a+b, |a-b| ve a*b islemlerinde sira onemsizdir. Bu yuzden\n"
           "  19.29 yontemi ayni cift icindeki yer degisimini HIC yakalayamaz.\n"
           "  Damm algoritmasi iki hata turunu de eksiksiz yakalar.\n",
           SARI, NORMAL);
}

/* ------------------------------ 6) HTML RAPOR ---------------------------- */

/* Dosyadan gelen metni HTML icinde guvenli bicimde yazar */
static void htmlMetinYaz(FILE *f, const char *metin)
{
    for (; *metin != '\0'; metin++) {        /* pointer ile karakter gez */
        if (*metin == '<')      fputs("&lt;", f);
        else if (*metin == '>') fputs("&gt;", f);
        else if (*metin == '&') fputs("&amp;", f);
        else                    fputc(*metin, f);
    }
}

static void htmlRapor(const GirisListesi *liste)
{
    Istatistik s;
    int i;
    char tarih[32];
    time_t simdi = time(NULL);
    FILE *f;

    baslikYaz("HTML RAPOR");
    if (liste->adet == 0) {
        printf("  Raporlanacak kayit yok.\n");
        return;
    }
    istatistikHesapla(liste, &s);
    f = fopen(RAPOR_DOSYASI, "w");
    if (f == NULL) {
        printf("%s  HATA: %s yazilamadi.%s\n", KIRMIZI, RAPOR_DOSYASI, NORMAL);
        return;
    }
    strftime(tarih, sizeof tarih, "%d.%m.%Y %H:%M", localtime(&simdi));

    /* Turkce harfler HTML kodu olarak yazilir: &#305; = i (noktasiz) vb. */
    fprintf(f,
        "<!DOCTYPE html>\n<html lang=\"tr\"><head><meta charset=\"utf-8\">\n"
        "<meta name=\"viewport\" content=\"width=device-width\">\n"
        "<title>Kamp&uuml;s Giri&#351; Raporu</title>\n<style>\n"
        "body{font-family:Segoe UI,Arial,sans-serif;background:#f3f5f8;color:#1c2733;margin:0}\n"
        "header{background:#12324f;color:#fff;padding:28px}\n"
        "h1{margin:0 0 6px;font-size:26px}h2{font-size:18px;margin:28px 0 12px}\n"
        "main,header div{max-width:860px;margin:auto}main{padding:24px 28px}\n"
        ".k{display:flex;gap:14px;flex-wrap:wrap}\n"
        ".k div{flex:1;min-width:130px;background:#fff;border-radius:8px;padding:16px}\n"
        ".k b{display:block;font-size:30px}\n"
        ".c{display:flex;height:26px;border-radius:6px;overflow:hidden}\n"
        "table{width:100%%;border-collapse:collapse;background:#fff}\n"
        "th,td{text-align:left;padding:9px 12px;border-bottom:1px solid #e3e8ee}\n"
        "td.n{font-family:Consolas,monospace}\n"
        "</style></head><body>\n");
    fprintf(f, "<header><div><h1>Kamp&uuml;s Giri&#351; G&uuml;venlik Raporu</h1>"
               "Olu&#351;turulma: %s</div></header>\n<main>\n", tarih);

    fprintf(f, "<div class=\"k\"><div><b>%d</b>Toplam giri&#351;</div>"
               "<div><b style=\"color:#1b7f4b\">%d</b>Ge&ccedil;erli</div>"
               "<div><b style=\"color:#c0392b\">%d</b>Ge&ccedil;ersiz</div>"
               "<div><b>%u</b>Farkl&#305; &ouml;&#287;renci</div></div>\n",
            s.toplam, s.gecerli, s.yanlis + s.bozuk, liste->tablo.dolu);

    fprintf(f, "<h2>Da&#287;&#305;l&#305;m</h2><div class=\"c\">"
               "<i style=\"flex:%d;background:#1b7f4b\"></i>"
               "<i style=\"flex:%d;background:#c0392b\"></i>"
               "<i style=\"flex:%d;background:#d99a1c\"></i></div>\n"
               "<p>Ye&#351;il: ge&ccedil;erli (%d) &middot; "
               "K&#305;rm&#305;z&#305;: yanl&#305;&#351; denetim rakam&#305; (%d) &middot; "
               "Sar&#305;: bozuk bi&ccedil;im (%d)</p>\n",
            s.gecerli, s.yanlis, s.bozuk, s.gecerli, s.yanlis, s.bozuk);

    fprintf(f, "<h2>Ge&ccedil;ersiz numaralar</h2>\n<table><tr><th>S&#305;ra</th>"
               "<th>Numara</th><th>c1 + c2 + c3</th><th>Beklenen x</th>"
               "<th>Yaz&#305;lan x</th></tr>\n");
    for (i = 0; i < liste->adet; i++) {
        const Ogrenci *o = &liste->kayit[i];
        if (o->durum == GECERLI)
            continue;
        fprintf(f, "<tr><td>%d</td><td class=\"n\">", i + 1);
        htmlMetinYaz(f, o->metin);
        if (o->durum == YANLIS_DENETIM)
            fprintf(f, "</td><td>%d + %d + %d = %d</td><td>%d</td><td>%d</td></tr>\n",
                    o->c1, o->c2, o->c3, o->c1 + o->c2 + o->c3, o->beklenen, o->x);
        else
            fprintf(f, "</td><td colspan=\"3\">Bi&ccedil;im hatal&#305;</td></tr>\n");
    }
    fprintf(f, "</table>\n</main></body></html>\n");
    fclose(f);
    printf("  %s%s olusturuldu.%s Cift tiklayip tarayicida acabilirsiniz.\n",
           YESIL, RAPOR_DOSYASI, NORMAL);
}

/* ------------------------------ 7) TEST VERISI URETME -------------------- */

static void testVerisiUret(GirisListesi *liste)
{
    char yanit[16];
    int i, h, adet, x, r[6], c1, c2, c3;
    FILE *dosya;

    baslikYaz("RASTGELE TEST VERISI");
    if (!klavyedenOku("  Kac numara uretilsin? (1-100000): ", yanit, sizeof yanit))
        return;
    adet = atoi(yanit);
    if (adet < 1 || adet > 100000) {
        printf("  Gecersiz adet, islem iptal edildi.\n");
        return;
    }
    dosya = fopen(GIRIS_DOSYASI, "r");       /* var olan dosyayi koru */
    if (dosya != NULL) {
        fclose(dosya);
        if (!klavyedenOku("  girisler.txt silinip yeniden yazilacak. Emin misiniz? (E/H): ",
                          yanit, sizeof yanit) ||
            (yanit[0] != 'E' && yanit[0] != 'e')) {
            printf("  Islem iptal edildi, dosya degismedi.\n");
            return;
        }
    }
    dosya = fopen(GIRIS_DOSYASI, "w");
    if (dosya == NULL) {
        printf("%s  HATA: %s yazilamadi.%s\n", KIRMIZI, GIRIS_DOSYASI, NORMAL);
        return;
    }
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
    printf("  %d numara %s dosyasina yazildi.\n", adet, GIRIS_DOSYASI);
    dosyayiOku(liste);
}

/* ------------------------------ ANA PROGRAM ------------------------------ */

static void menuYaz(const GirisListesi *liste)
{
    printf("\n%s+----------------------------------------------------+\n"
           "|          KAMPUS GIRIS GUVENLIK SISTEMI             |\n"
           "+----------------------------------------------------+%s\n",
           MAVI, NORMAL);
    printf("   Yuklu kayit: %d\n\n", liste->adet);
    printf("   1  Dosyayi denetle, gecersizleri kaydet (Soru 19.29)\n"
           "   2  Numara incele ve duzeltme oner\n"
           "   3  Canli turnike simulasyonu\n"
           "   4  Istatistikler\n"
           "   5  Guvenlik testi (19.29 ve Damm karsilastirmasi)\n"
           "   6  HTML rapor olustur\n"
           "   7  Rastgele test verisi uret\n"
           "   0  Cikis\n\n");
}

int main(void)
{
    GirisListesi liste = { NULL, 0, 0, { NULL, 0, 0 } };
    char secim[16];

    ekraniHazirla();
    srand((unsigned)time(NULL));
    dosyayiOku(&liste);

    for (;;) {
        menuYaz(&liste);
        if (!klavyedenOku("   Seciminiz: ", secim, sizeof secim))
            break;                           /* girdi bitti */
        if (strcmp(secim, "0") == 0)
            break;
        if (strlen(secim) != 1)
            secim[0] = '?';                  /* "12" gibi girisleri reddet */

        switch (secim[0]) {
            case '1': dosyaDenetimi(&liste);       break;
            case '2': tekNumaraIncele(&liste);     break;
            case '3': turnikeSimulasyonu(&liste);  break;
            case '4': istatistikGoster(&liste);    break;
            case '5': guvenlikTesti();             break;
            case '6': htmlRapor(&liste);           break;
            case '7': testVerisiUret(&liste);      break;
            default:
                printf("%s   Lutfen 0-7 arasinda bir secim yapin.%s\n", SARI, NORMAL);
                continue;
        }
        if (!klavyedenOku("\n  Menuye donmek icin Enter'a basin...", secim, sizeof secim))
            break;
    }
    listeyiBosalt(&liste);                   /* ayrilan bellegi geri ver */
    printf("\n  Program sonlandi. Iyi gunler!\n");
    return 0;
}
