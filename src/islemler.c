/* islemler.c - Menudeki islemler
 * Hesaplar diger modullerde yapilir, burada yalnizca sonuclar gosterilir. */
#include "islemler.h"
#include "duzeltme.h"
#include "ekran.h"
#include "guvenlik.h"
#include "istatistik.h"
#include "rapor.h"

#include <stdio.h>
#include <stdlib.h>

#define EN_COK_LISTESI 5           /* istatistikte gosterilen ogrenci sayisi */

int girisleriYukle(GirisListesi *liste)
{
    switch (dosyayiOku(liste)) {
        case OKUMA_TAMAM:
            return 1;
        case DOSYA_ACILAMADI:
            hataYaz(GIRIS_DOSYASI, "acilamadi. Program ile ayni klasorde olmali.");
            printf("  (Menuden 7'yi secerek ornek veri uretebilirsiniz.)\n");
            return 0;
        case BELLEK_YETERSIZ:
            hataYaz("", "Bellek yetersiz.");
            return 0;
    }
    return 0;
}

/* ------------------------------ 1) DOSYA DENETIMI ------------------------ */

void dosyaDenetimi(GirisListesi *liste)
{
    int i, yazilan;

    baslikYaz("DOSYA DENETIMI (SORU 19.29)");
    if (!girisleriYukle(liste))
        return;
    yazilan = gecersizleriYaz(liste);
    if (yazilan < 0) {
        hataYaz(GECERSIZ_DOSYASI, "yazilamadi.");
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

/* Gecersiz numaranin duzeltme adaylarini listeler */
static void adaylariGoster(const Ogrenci *ogr, const GirisListesi *liste)
{
    Aday adaylar[EN_FAZLA_ADAY];
    int i, adet = adaylariBul(ogr, &liste->tablo, adaylar);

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

void tekNumaraIncele(GirisListesi *liste)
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
        adaylariGoster(&o, liste);
    }
}

/* ------------------------------ 3) TURNIKE SIMULASYONU ------------------- */

void turnikeSimulasyonu(GirisListesi *liste)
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

static double yuzde(int parca, int butun)
{
    return butun > 0 ? 100.0 * parca / butun : 0.0;
}

/* En cok giris yapan numaralari cubuk grafikle gosterir */
static void enCokGirenler(const SayacTablosu *tablo)
{
    Hucre *dizi = girisSirasi(tablo);
    unsigned i;

    if (dizi == NULL)
        return;
    printf("\n  En cok giris yapanlar\n");
    for (i = 0; i < tablo->dolu && i < EN_COK_LISTESI; i++) {
        char etiket[16];
        sprintf(etiket, "%u. %06d", i + 1, dizi[i].no);
        cubukCiz(etiket, dizi[i].adet, dizi[0].adet, MAVI);
        printf("%d giris\n", dizi[i].adet);
    }
    free(dizi);
}

void istatistikGoster(GirisListesi *liste)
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

static void sinamaSatiri(const char *etiket, double kitap, double damm)
{
    char a[16], b[16];
    sprintf(a, "%%%.1f", kitap);
    sprintf(b, "%%%.1f", damm);
    cubukCiz(etiket, kitap, 100, kitap > 95 ? YESIL : SARI);
    printf("%6s   %6s\n", a, b);             /* sutunlar saga hizali */
}

/* Kitaptaki yontemi Damm algoritmasiyla ayni test altinda karsilastirir */
void guvenlikTesti(GirisListesi *liste)
{
    static const char *haneAdi[6] =
        { "a1 yanlis", "b1 yanlis", "a2 yanlis", "b2 yanlis", "a3 yanlis", "b3 yanlis" };
    static const char *ciftAdi[5] =
        { "a1 <-> b1", "b1 <-> a2", "a2 <-> b2", "b2 <-> a3", "a3 <-> b3" };
    SinamaSonucu kitap, damm;
    int h;

    (void)liste;                             /* test dosyadan bagimsizdir */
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

void htmlRapor(GirisListesi *liste)
{
    baslikYaz("HTML RAPOR");
    if (liste->adet == 0) {
        printf("  Raporlanacak kayit yok.\n");
        return;
    }
    if (!htmlRaporYaz(liste)) {
        hataYaz(RAPOR_DOSYASI, "yazilamadi.");
        return;
    }
    printf("  %s%s olusturuldu.%s Cift tiklayip tarayicida acabilirsiniz.\n",
           YESIL, RAPOR_DOSYASI, NORMAL);
}

/* ------------------------------ 7) TEST VERISI URETME -------------------- */

void testVerisiUret(GirisListesi *liste)
{
    char yanit[16];
    int adet;

    baslikYaz("RASTGELE TEST VERISI");
    if (!klavyedenOku("  Kac numara uretilsin? (1-100000): ", yanit, sizeof yanit))
        return;
    adet = atoi(yanit);
    if (adet < 1 || adet > 100000) {
        printf("  Gecersiz adet, islem iptal edildi.\n");
        return;
    }
    if (girisDosyasiVarMi()) {               /* var olan dosyayi koru */
        if (!klavyedenOku("  girisler.txt silinip yeniden yazilacak. Emin misiniz? (E/H): ",
                          yanit, sizeof yanit) ||
            (yanit[0] != 'E' && yanit[0] != 'e')) {
            printf("  Islem iptal edildi, dosya degismedi.\n");
            return;
        }
    }
    if (!rastgeleDosyaYaz(adet)) {
        hataYaz(GIRIS_DOSYASI, "yazilamadi.");
        return;
    }
    printf("  %d numara %s dosyasina yazildi.\n", adet, GIRIS_DOSYASI);
    girisleriYukle(liste);
}
