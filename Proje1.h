

#ifndef PROJE1_H
#define PROJE1_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>


typedef struct
{
    char *yemekAdi;
    char **malzemeler;
    int malzemeSayisi;
    unsigned short bolumKodu;
    float fiyat;
    int kalori;
} Yemek;

typedef struct
{
    char *bolumAdi;
    unsigned short bolumKodu;
    Yemek *yemekler;
    int yemekSayisi;
    int kapasite;
} MenuBolumu;


// 1. Bolum olusturma
MenuBolumu BolumOlustur(const char *ad, unsigned short kod);

// 2. Yemek olusturma
Yemek YemekOlustur(
    const char *ad,
    const char *malzemeMetni,
    unsigned short kod,
    float fiyat,
    int kalori
);

// 3. Yemek ekleme
int YemekEkle(MenuBolumu *menu, int bolumSayisi, Yemek yeni);

// 4. Yemek bilgilerini yazdirma
void YemekBilgileriniYazdir(const Yemek *y);

// 5. Bolum bilgilerini yazdirma
void BolumBilgileriniYazdir(const MenuBolumu *b);

// 6. Tum menuyu yazdirma
void TumMenuyuYazdir(const MenuBolumu *menu, int bolumSayisi);

// 7. Ortalama kalori hesaplama
float OrtalamaKaloriHesapla(const MenuBolumu *b);

// 8. Malzeme iceren yemekleri listeleme
void MalzemeIcerenYemekleriListele(
    const MenuBolumu *menu,
    int bolumSayisi,
    const char *malzeme
);

// 9. En ucuz yemekleri yazdirma
void EnUcuzYemekleriYazdir(
    const MenuBolumu *menu,
    int bolumSayisi
);

// 10. Fiyat arttirma
void FiyatArttir(
    MenuBolumu *menu,
    int bolumSayisi,
    unsigned short bolumKodu,
    float yuzde
);

// 11. Diziyi dosyaya yazma
void DiziyiDosyayaYaz(
    const MenuBolumu *menu,
    int bolumSayisi
);

// 12. Dosyadan diziye aktarma
void DosyadanDiziyeAktar(
    MenuBolumu **menuPtr,
    int *bolumSayisiPtr
);

// Bellek temizleme
void BellegiIadeEt(MenuBolumu *menu, int bolumSayisi);

#endif