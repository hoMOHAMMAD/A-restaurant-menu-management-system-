

#include "Proje1.h"

void SatirOku(const char *mesaj, char *dizi, int boyut)
{
    printf("%s", mesaj);

    if (fgets(dizi, boyut, stdin) != NULL) {
        dizi[strcspn(dizi, "\n")] = '\0';
    }
}

int SayiOku(const char *mesaj)
{
    char satir[100];
    int sayi;

    while (1) {
        SatirOku(mesaj, satir, sizeof(satir));

        if (sscanf(satir, "%d", &sayi) == 1)
            return sayi;

        printf("Hatali giris Tekrar deneyin.\n");
    }
}

float OndalikOku(const char *mesaj)
{
    char satir[100];
    float sayi;

    while (1) {
        SatirOku(mesaj, satir, sizeof(satir));

        if (sscanf(satir, "%f", &sayi) == 1)
            return sayi;

        printf("Hatali giris Tekrar deneyin.\n");
    }
}

void BolumleriListele(const MenuBolumu *menu, int bolumSayisi)
{
    printf("\n===== BOLUM LISTESI =====\n");

    for (int i = 0; i < bolumSayisi; i++) {
        printf("%d. %s (Kod: %hu)\n",
               i + 1,
               menu[i].bolumAdi,
               menu[i].bolumKodu);
    }
}

void MenuGoster(void)
{
    printf("\n========== RESTORAN MENU YONETIMI ==========\n");
    printf("1. Tum menuyu goruntule\n");
    printf("2. Bolumleri listele\n");
    printf("3. Bir bolumun yemeklerini goruntule\n");
    printf("4. Yeni yemek ekle\n");
    printf("5. Malzemeye gore yemek ara\n");
    printf("6. Bir bolumun ortalama kalorisini hesapla\n");
    printf("7. En ucuz yemekleri goster\n");
    printf("8. Bolum fiyatlarini arttir\n");
    printf("9. Menuyu dosyaya kaydet\n");
    printf("0. Cikis\n");
    printf("============================================\n");
}

int main(void)
{
    MenuBolumu *menu = NULL;
    int bolumSayisi = 0;
    int secim;

    printf("Restoran Menu Yonetimi Baslatiliyor...\n");

    DosyadanDiziyeAktar(&menu, &bolumSayisi);

    if (menu == NULL || bolumSayisi == 0) {
        printf("Menu yuklenemedi Dosyalari kontrol edin.\n");
        return 1;
    }

    printf("Menu basariyla yuklendi.\n");

    do {
        MenuGoster();
        secim = SayiOku("Seciminiz: ");

        switch (secim) {

        case 1:
            TumMenuyuYazdir(menu, bolumSayisi);
            break;

        case 2:
            BolumleriListele(menu, bolumSayisi);
            break;

        case 3: {
            BolumleriListele(menu, bolumSayisi);

            int sira = SayiOku("Bolum numarasini girin: ");

            if (sira >= 1 && sira <= bolumSayisi) {
                BolumBilgileriniYazdir(&menu[sira - 1]);
            } else {
                printf("Gecersiz bolum numarasi\n");
            }
            break;
        }

        case 4: {
            char ad[256];
            char malzemeler[1024];

            BolumleriListele(menu, bolumSayisi);

            int sira = SayiOku("Yemegin eklenecegi bolum numarasi: ");

            if (sira < 1 || sira > bolumSayisi) {
                printf("Gecersiz bolum!\n");
                break;
            }

            SatirOku("Yemek adi: ", ad, sizeof(ad));
            SatirOku("Malzemeler (virgul ile ayirin): ",
                     malzemeler, sizeof(malzemeler));

            float fiyat = OndalikOku("Fiyat: ");
            int kalori = SayiOku("Kalori: ");

            if (ad[0] == '\0' || fiyat < 0 || kalori < 0) {
                printf("Gecersiz yemek bilgileri\n");
                break;
            }

            Yemek yeni = YemekOlustur(
                ad,
                malzemeler,
                menu[sira - 1].bolumKodu,
                fiyat,
                kalori
            );

            if (YemekEkle(menu, bolumSayisi, yeni)) {
                printf("Yemek basariyla eklendi\n");
                DiziyiDosyayaYaz(menu, bolumSayisi);
            } else {
                printf("Yemek eklenemedi\n");
            }
            break;
        }

        case 5: {
            char malzeme[256];

            SatirOku("Aranacak malzeme: ",
                     malzeme, sizeof(malzeme));

            MalzemeIcerenYemekleriListele(
                menu, bolumSayisi, malzeme
            );
            break;
        }

        case 6: {
            BolumleriListele(menu, bolumSayisi);

            int sira = SayiOku("Bolum numarasini girin: ");

            if (sira >= 1 && sira <= bolumSayisi) {
                float ortalama =
                    OrtalamaKaloriHesapla(&menu[sira - 1]);

                printf("Ortalama kalori: %.2f\n", ortalama);
            } else {
                printf("Gecersiz bolum numarasi\n");
            }
            break;
        }

        case 7:
            EnUcuzYemekleriYazdir(menu, bolumSayisi);
            break;

        case 8: {
            BolumleriListele(menu, bolumSayisi);

            int sira = SayiOku("Fiyati artirilacak bolum numarasi: ");

            if (sira < 1 || sira > bolumSayisi) {
                printf("Gecersiz bolum\n");
                break;
            }

            float yuzde = OndalikOku("Artis yuzdesi: ");

            if (yuzde < 0) {
                printf("Yuzde negatif olamaz\n");
                break;
            }

            FiyatArttir(
                menu,
                bolumSayisi,
                menu[sira - 1].bolumKodu,
                yuzde
            );

            DiziyiDosyayaYaz(menu, bolumSayisi);
            printf("Fiyatlar guncellendi ve kaydedildi.\n");
            break;
        }

        case 9:
            DiziyiDosyayaYaz(menu, bolumSayisi);
            break;

        case 0:
            DiziyiDosyayaYaz(menu, bolumSayisi);
            printf("Programdan cikiliyor...\n");
            break;

        default:
            printf("Gecersiz secim! Tekrar deneyin.\n");
        }

    } while (secim != 0);

    BellegiIadeEt(menu, bolumSayisi);

    printf("Bellek basariyla iade edildi.\n");

    return 0;
}
