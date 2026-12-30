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
 *  Derleme: README.md dosyasina bakiniz (Windows: derle.bat, digerleri: make)
 * ============================================================================
 */
#include "ekran.h"
#include "islemler.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

/* Menunun bir satiri: ekranda gorunen ad ve calistirilacak islem */
typedef struct {
    const char *ad;
    void (*calistir)(GirisListesi *liste);
} MenuSatiri;

/* Yeni ozellik eklemek icin bu tabloya tek satir yazmak yeterlidir.
 * Dizideki ilk satir menude 1 numarali secimdir. */
static const MenuSatiri MENU[] = {
    { "Dosyayi denetle, gecersizleri kaydet (Soru 19.29)", dosyaDenetimi      },
    { "Numara incele ve duzeltme oner",                    tekNumaraIncele    },
    { "Canli turnike simulasyonu",                         turnikeSimulasyonu },
    { "Istatistikler",                                     istatistikGoster   },
    { "Guvenlik testi (19.29 ve Damm karsilastirmasi)",    guvenlikTesti      },
    { "HTML rapor olustur",                                htmlRapor          },
    { "Rastgele test verisi uret",                         testVerisiUret     }
};
#define MENU_ADEDI ((int)(sizeof MENU / sizeof MENU[0]))

static void menuYaz(int kayitSayisi)
{
    int i;
    printf("\n%s+----------------------------------------------------+\n"
           "|          KAMPUS GIRIS GUVENLIK SISTEMI             |\n"
           "+----------------------------------------------------+%s\n",
           MAVI, NORMAL);
    printf("   Yuklu kayit: %d\n\n", kayitSayisi);
    for (i = 0; i < MENU_ADEDI; i++)
        printf("   %d  %s\n", i + 1, MENU[i].ad);
    printf("   0  Cikis\n\n");
}

/* Metni menu secimine cevirir, tek rakamli gecerli bir secim degilse -1 */
static int secimiCoz(const char *metin)
{
    int secim = metin[0] - '0';
    if (strlen(metin) != 1 || secim < 0 || secim > MENU_ADEDI)
        return -1;
    return secim;
}

int main(void)
{
    GirisListesi liste = { NULL, 0, 0, { NULL, 0, 0 } };
    char yanit[16];
    int secim;

    ekraniHazirla();
    srand((unsigned)time(NULL));
    girisleriYukle(&liste);

    for (;;) {
        menuYaz(liste.adet);
        if (!klavyedenOku("   Seciminiz: ", yanit, sizeof yanit))
            break;                           /* girdi bitti */
        secim = secimiCoz(yanit);
        if (secim == 0)
            break;
        if (secim < 0) {
            printf("%s   Lutfen 0-%d arasinda bir secim yapin.%s\n",
                   SARI, MENU_ADEDI, NORMAL);
            continue;
        }
        MENU[secim - 1].calistir(&liste);    /* fonksiyon pointer'i ile cagir */
        if (!klavyedenOku("\n  Menuye donmek icin Enter'a basin...", yanit, sizeof yanit))
            break;
    }
    listeyiBosalt(&liste);                   /* ayrilan bellegi geri ver */
    printf("\n  Program sonlandi. Iyi gunler!\n");
    return 0;
}
