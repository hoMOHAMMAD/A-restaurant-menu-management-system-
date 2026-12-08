
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "Proje1.h"


// 1

MenuBolumu BolumOlustur(const char *ad, unsigned short kod)
{
    MenuBolumu bolum = {0};

    if (ad == NULL || strlen(ad) == 0 || strlen(ad) > 30)
        return bolum;

    bolum.bolumAdi = malloc(strlen(ad) + 1);

    if (bolum.bolumAdi == NULL)
        return bolum;

    strcpy(bolum.bolumAdi, ad);

    bolum.bolumKodu = kod;

    bolum.yemekler = malloc(2 * sizeof(Yemek));

    if (bolum.yemekler == NULL) {
        free(bolum.bolumAdi);
        bolum.bolumAdi = NULL;
        return bolum;
    }

    bolum.yemekSayisi = 0;
    bolum.kapasite = 2;

    return bolum;
}

// 2

Yemek YemekOlustur(const char *ad, const char *malzemeMetni,unsigned short kod, float fiyat, int kalori)
{
    Yemek yemek = {0};

    if (ad == NULL || strlen(ad) == 0 || strlen(ad) > 40)
        return yemek;

    yemek.yemekAdi = malloc(strlen(ad) + 1);

    if (yemek.yemekAdi == NULL)
        return yemek;

    strcpy(yemek.yemekAdi, ad);

    yemek.bolumKodu = kod;
    yemek.fiyat = fiyat;
    yemek.kalori = kalori;

    if (malzemeMetni == NULL || malzemeMetni[0] == '\0') {
        yemek.malzemeler = NULL;
        yemek.malzemeSayisi = 0;
        return yemek;
    }

    int sayac = 1;

    for (int i = 0; malzemeMetni[i] != '\0'; i++) {
        if (malzemeMetni[i] == ',')
            sayac++;
    }

    yemek.malzemeler = malloc(sayac * sizeof(char *));

    if (yemek.malzemeler == NULL) {
        free(yemek.yemekAdi);
        yemek.yemekAdi = NULL;
        return yemek;
    }

    yemek.malzemeSayisi = 0;

    const char *baslangic = malzemeMetni;

    for (int i = 0; i < sayac; i++) {

        const char *son = strchr(baslangic, ',');

        int uzunluk;

        if (son != NULL)
            uzunluk = son - baslangic;
        else
            uzunluk = strlen(baslangic);

        yemek.malzemeler[i] = malloc(uzunluk + 1);

        if (yemek.malzemeler[i] == NULL) {

            for (int j = 0; j < i; j++)
                free(yemek.malzemeler[j]);

            free(yemek.malzemeler);
            free(yemek.yemekAdi);

            yemek.yemekAdi = NULL;
            yemek.malzemeler = NULL;
            yemek.malzemeSayisi = 0;

            return yemek;
        }

        strncpy(yemek.malzemeler[i], baslangic, uzunluk);
        yemek.malzemeler[i][uzunluk] = '\0';

        yemek.malzemeSayisi++;

        if (son != NULL)
            baslangic = son + 1;
    }

    return yemek;
}


// 3


int YemekEkle(MenuBolumu *menu, int bolumSayisi, Yemek yeni)
{
    for (int i = 0; i < bolumSayisi; i++)
    {
        if (menu[i].bolumKodu == yeni.bolumKodu)
        {
            if (menu[i].yemekSayisi == menu[i].kapasite)
            {
                int yeniKapasite = menu[i].kapasite * 2;

                Yemek *gecici = realloc(
                    menu[i].yemekler,
                    yeniKapasite * sizeof(Yemek)
                );

                if (gecici == NULL)
                {
                    printf("Bellek ayirma hatasi!\n");

                    free(yeni.yemekAdi);

                    for (int j = 0; j < yeni.malzemeSayisi; j++)
                        free(yeni.malzemeler[j]);

                    free(yeni.malzemeler);

                    return 0;
                }

                menu[i].yemekler = gecici;
                menu[i].kapasite = yeniKapasite;
            }

            menu[i].yemekler[menu[i].yemekSayisi] = yeni;
            menu[i].yemekSayisi++;

            return 1;
        }
    }

    printf("Bolum bulunamadi!\n");

    free(yeni.yemekAdi);

    for (int j = 0; j < yeni.malzemeSayisi; j++)
        free(yeni.malzemeler[j]);

    free(yeni.malzemeler);

    return 0;
}


// 4
void YemekBilgileriniYazdir(const Yemek *y)
{
    printf("\nYemek Adi: %s\n", y->yemekAdi);

    printf("Bolum Kodu: %hu\n", y->bolumKodu);

    printf("Fiyat: %.2f TL\n", y->fiyat);

    printf("Kalori: %d kcal\n", y->kalori);

    printf("Malzemeler: ");

    for (int i = 0; i < y->malzemeSayisi; i++)
    {
        printf("%s", y->malzemeler[i]);

        if (i < y->malzemeSayisi - 1)
        {
            printf(",");
        }
    }

    printf("\n");
}
// 5
void BolumBilgileriniYazdir(const MenuBolumu *b)
{
    printf("\nBolum Adi: %s\n", b->bolumAdi);

    printf("Bolum Kodu: %hu\n", b->bolumKodu);

    printf("Yemek Sayisi: %d\n", b->yemekSayisi);

    printf("Kapasite: %d\n", b->kapasite);
}
// 6
void TumMenuyuYazdir(const MenuBolumu *menu, int bolumSayisi)
{
    for (int i = 0; i < bolumSayisi; i++)
    {
        printf("\n========== MENU BOLUMU ==========\n");

        // Bolum bilgilerini yazdir
        BolumBilgileriniYazdir(&menu[i]);

        printf("\n---------- YEMEKLER ----------\n");

        // Bolumdeki yemekleri yazdir
        for (int j = 0; j < menu[i].yemekSayisi; j++)
        {
            YemekBilgileriniYazdir(&menu[i].yemekler[j]);
        }

        printf("\n================================\n");
    }
}
// 7
float OrtalamaKaloriHesapla(const MenuBolumu *b)
{
    int toplamKalori = 0;

    // Yemek yoksa 0 dondur
    if (b->yemekSayisi == 0)
    {
        return 0;
    }

    // Kalorileri topla
    for (int i = 0; i < b->yemekSayisi; i++)
    {
        toplamKalori += b->yemekler[i].kalori;
    }

    // Ortalama hesapla
    return (float)toplamKalori / b->yemekSayisi;
}
// 8
void MalzemeIcerenYemekleriListele(
    const MenuBolumu *menu,
    int bolumSayisi,
    const char *malzeme)
{
    int bulundu = 0;

    for (int i = 0; i < bolumSayisi; i++)
    {
        for (int j = 0; j < menu[i].yemekSayisi; j++)
        {
            for (int k = 0; k < menu[i].yemekler[j].malzemeSayisi; k++)
            {
                if (strcmp(menu[i].yemekler[j].malzemeler[k], malzeme) == 0)
                {
                    printf("\nBolum: %s\n", menu[i].bolumAdi);

                    YemekBilgileriniYazdir(&menu[i].yemekler[j]);

                    bulundu = 1;

                    break;
                }
            }
        }
    }

    if (bulundu == 0)
    {
        printf("\nBu malzemeyi iceren yemek bulunamadi.\n");
    }
}

// 9
void EnUcuzYemekleriYazdir(const MenuBolumu *menu, int bolumSayisi)
{
    for (int i = 0; i < bolumSayisi; i++)
    {
        printf("\n========== %s ==========\n", menu[i].bolumAdi);

        // Bolumde yemek yoksa
        if (menu[i].yemekSayisi == 0)
        {
            printf("yemek yok\n");
            continue;
        }

        // Ilk yemegi en ucuz kabul et
        int enUcuzIndex = 0;

        // Diger yemeklerle fiyat karsilastir
        for (int j = 1; j < menu[i].yemekSayisi; j++)
        {
            if (menu[i].yemekler[j].fiyat <
                menu[i].yemekler[enUcuzIndex].fiyat)
            {
                enUcuzIndex = j;
            }
        }

        // En ucuz yemegi yazdir
        YemekBilgileriniYazdir(&menu[i].yemekler[enUcuzIndex]);
    }
}
// 10
void FiyatArttir(MenuBolumu *menu, int bolumSayisi,
                 unsigned short bolumKodu, float yuzde)
{
    for (int i = 0; i < bolumSayisi; i++)
    {
        // Bolum kodunu kontrol et
        if (menu[i].bolumKodu == bolumKodu)
        {
            // Bolumdeki tum yemeklerin fiyatini artir
            for (int j = 0; j < menu[i].yemekSayisi; j++)
            {
                menu[i].yemekler[j].fiyat *= (1 + yuzde / 100);
            }

            printf("Fiyatlar basariyla artirildi.\n");

            return;
        }
    }

    printf("Bolum bulunamadi!\n");
}
// 11


// file dosyaya yazma
void DiziyiDosyayaYaz(const MenuBolumu *menu, int bolumSayisi)
{
    FILE *bolumDosyasi;
    FILE *yemekDosyasi;

    int i, j;

    /* Bölüm dosyasını aç */
    bolumDosyasi = fopen("bolumler.txt", "w");

    if (bolumDosyasi == NULL)
    {
        printf("bolumler.txt dosyasi acilamadi!\n");
        return;
    }

    /* Yemek dosyasını aç */
    yemekDosyasi = fopen("yemekler.txt", "w");

    if (yemekDosyasi == NULL)
    {
        printf("yemekler.txt dosyasi acilamadi!\n");
        fclose(bolumDosyasi);
        return;
    }

    /* Bölümleri dosyaya yaz */
    for (i = 0; i < bolumSayisi; i++)
    {
        fprintf(bolumDosyasi, "%s;%hu\n",
                menu[i].bolumAdi,
                menu[i].bolumKodu);
    }

    /* Yemekleri dosyaya yaz */
    for (i = 0; i < bolumSayisi; i++)
    {
        for (j = 0; j < menu[i].yemekSayisi; j++)
        {
            Yemek *y = &menu[i].yemekler[j];

            /* Yemek adı */
            fprintf(yemekDosyasi, "%s;", y->yemekAdi);

            /* Malzemeleri virgülle ayırarak yaz */
            for (int k = 0; k < y->malzemeSayisi; k++)
            {
                fprintf(yemekDosyasi, "%s", y->malzemeler[k]);

                if (k < y->malzemeSayisi - 1)
                {
                    fprintf(yemekDosyasi, ",");
                }
            }

            /* Bölüm kodu, fiyat ve kalori */
            fprintf(yemekDosyasi, ";%hu;%.2f;%d\n",
                    y->bolumKodu,
                    y->fiyat,
                    y->kalori);
        }
    }

    fclose(bolumDosyasi);
    fclose(yemekDosyasi);

    printf("Menu dosyalara basariyla yazildi.\n");
}


// 12


void DosyadanDiziyeAktar(MenuBolumu **menuPtr, int *bolumSayisiPtr)
{
    FILE *dosya;
    char satir[2048];

    int kapasite = 2;

    *menuPtr = NULL;
    *bolumSayisiPtr = 0;

    // Ana dizi için bellek ayır
    *menuPtr = malloc(kapasite * sizeof(MenuBolumu));

    if (*menuPtr == NULL) {
        printf("Bellek ayirma hatasi!\n");
        return;
    }

    // 1. Bolumler
    dosya = fopen("bolumler.txt", "r");

    if (dosya == NULL) {
        printf("bolumler.txt bulunamadi!\n");
        free(*menuPtr);
        *menuPtr = NULL;
        return;
    }

    while (fgets(satir, sizeof(satir), dosya) != NULL)
    {
        satir[strcspn(satir, "\r\n")] = '\0';

        char *ayrac = strchr(satir, ';');

        if (ayrac == NULL)
            continue;

        *ayrac = '\0';

        char *bolumAdi = satir;

        unsigned short bolumKodu =
            (unsigned short)strtoul(ayrac + 1, NULL, 10);

        // Eğer mevcut kapasite doluysa, kapasiteyi iki katına çıkar
        if (*bolumSayisiPtr == kapasite)
        {
            kapasite *= 2;

            MenuBolumu *gecici = realloc(
                *menuPtr,
                kapasite * sizeof(MenuBolumu)
            );

            if (gecici == NULL) {
                printf("Bellek ayirma hatasi!\n");
                fclose(dosya);
                BellegiIadeEt(*menuPtr, *bolumSayisiPtr);
                *menuPtr = NULL;
                *bolumSayisiPtr = 0;
                return;
            }

            *menuPtr = gecici;
        }

        // Bolum olustur
        MenuBolumu yeniBolum =
            BolumOlustur(bolumAdi, bolumKodu);

        if (yeniBolum.bolumAdi == NULL ||
            yeniBolum.yemekler == NULL) {
            printf("Bolum olusturulamadi!\n");
            continue;
        }

        (*menuPtr)[*bolumSayisiPtr] = yeniBolum;
        (*bolumSayisiPtr)++;
    }

    fclose(dosya);

    // 2. Yemekler
    dosya = fopen("yemekler.txt", "r");

    if (dosya == NULL) {
        printf("yemekler.txt bulunamadi!\n");
        return;
    }

    while (fgets(satir, sizeof(satir), dosya) != NULL)
    {
        satir[strcspn(satir, "\r\n")] = '\0';

        char *yemekAdi = satir;

        char *malzemeMetni = strchr(yemekAdi, ';');
        if (malzemeMetni == NULL)
            continue;

        *malzemeMetni = '\0';
        malzemeMetni++;

        char *kodMetni = strchr(malzemeMetni, ';');
        if (kodMetni == NULL)
            continue;

        *kodMetni = '\0';
        kodMetni++;

        char *fiyatMetni = strchr(kodMetni, ';');
        if (fiyatMetni == NULL)
            continue;

        *fiyatMetni = '\0';
        fiyatMetni++;

        char *kaloriMetni = strchr(fiyatMetni, ';');
        if (kaloriMetni == NULL)
            continue;

        *kaloriMetni = '\0';
        kaloriMetni++;

        // Verileri dönüştür
        unsigned short kod =
            (unsigned short)strtoul(kodMetni, NULL, 10);

        float fiyat = strtof(fiyatMetni, NULL);
        int kalori = atoi(kaloriMetni);

        // Yemek olustur
        Yemek yeniYemek = YemekOlustur(
            yemekAdi,
            malzemeMetni,
            kod,
            fiyat,
            kalori
        );

        if (yeniYemek.yemekAdi == NULL)
            continue;

        // Yemegi uygun bolume ekle
        YemekEkle(
            *menuPtr,
            *bolumSayisiPtr,
            yeniYemek
        );
    }

    fclose(dosya);

    printf("Menu dosyalardan basariyla yuklendi.\n");
}

// memory temizleme fonksiyonu
void BellegiIadeEt(MenuBolumu *menu, int bolumSayisi)
{
    // Eğer menu NULL ise, bellek iade etmeye gerek yok
    if (menu == NULL)
        return;

    // Her bölüm için bellek iade et
    for (int i = 0; i < bolumSayisi; i++)
    {
        // Bolum adini temizle
        free(menu[i].bolumAdi);

        // Bolume ait tum yemekleri gez
        for (int j = 0; j < menu[i].yemekSayisi; j++)
        {
            // Tum yemek adlarini temizle
            free(menu[i].yemekler[j].yemekAdi);

            // Tum malzemeleri temizle
            for (int k = 0; k < menu[i].yemekler[j].malzemeSayisi; k++)
            {
                free(menu[i].yemekler[j].malzemeler[k]);
            }

            // Tum malzeme dizilerini temizle
            free(menu[i].yemekler[j].malzemeler);
        }

        // Tum yemek dizilerini temizle
        free(menu[i].yemekler);
    }

    // Ana dizi için bellek iade et
    free(menu);
}

