#include "Oyun.h"
#include "Ilce.h"
#include "Mahalle.h"
#include "Kisi.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/** * * @author Mehmet Efe ÖZSABAN - B241210058 - mehmet.ozsaban@ogr.sakarya.edu.tr
* @since 05.05.2026 
* * Simülasyonun tüm akışını,  nüfus artış ve bölünme algoritmalarını 
* ve veri okuma işlemlerini yürüten ana yönetim sınıfı.
* */

// Java da Faker ile ürettiğim verileri tutmak için diziler oluşturdum
char** kisiIsimHavuzu = NULL;
int toplamKayitliKisi = 0;
int siradakiIsimIndeksi = 0; 

char** yerlesimIsimHavuzu = NULL;
int toplamKayitliYerlesim = 0;
int siradakiYerlesimIndeksi = 0;

// txt dosyalarındaki verileri okuyup belleğe alan metodum
void _txtVerileriniBellegeCek() {
    // isim ve yerleşim verilerini okumak için txt dosyalarını açtım
    FILE* dosyaKisiler = fopen("kisiler.txt", "r");
    FILE* dosyaYerlesimler = fopen("yerlesimler.txt", "r");

    // Dosyaların bulunamaması durumunda programın çökmesini bu şekilde engelledim
    if (dosyaKisiler == NULL || dosyaYerlesimler == NULL) {
        printf("HATA: kisiler.txt veya yerlesimler.txt dizinde bulunamadi!\n");
        exit(1); 
    }

    char satirOkumaBuffer[150];

    // pdf kuralı gereği 10000 den fazla isim olduğu için 
    // sınırın aşılıp programın çökmemesi adına olması adına 15000 lik bellek ayırdım
    kisiIsimHavuzu = (char**)malloc(15000 * sizeof(char*)); 
    while (fgets(satirOkumaBuffer, sizeof(satirOkumaBuffer), dosyaKisiler)) {

        // Okunan satırın sonundaki alt satıra geçme karakterini temizledim
        satirOkumaBuffer[strcspn(satirOkumaBuffer, "\n")] = 0; 
        
        // Her isim için kelime uzunluğu kadar bellek ayırıp kelime havuzuna kopyaladım
        kisiIsimHavuzu[toplamKayitliKisi] = (char*)malloc(strlen(satirOkumaBuffer) + 1);
        strcpy(kisiIsimHavuzu[toplamKayitliKisi], satirOkumaBuffer);
        toplamKayitliKisi++;
    }
    fclose(dosyaKisiler); // dosyayı kapadım

    // java da 2000 tane yerleşim yeri ürettiğim için hata riskine karşı burada 3000 lik bir işaretçi dizisi ayırdım
    yerlesimIsimHavuzu = (char**)malloc(3000 * sizeof(char*)); 
    // dosyadaki tüm satırları okuyan döngüm
    while (fgets(satirOkumaBuffer, sizeof(satirOkumaBuffer), dosyaYerlesimler)) {
        // okuduğum satırın sonundaki boşluğu sildim
        satirOkumaBuffer[strcspn(satirOkumaBuffer, "\n")] = 0;
        //  sıradaki yerleşim yeri için kelimenin uzunluğu kadar bellek ayırdım
        yerlesimIsimHavuzu[toplamKayitliYerlesim] = (char*)malloc(strlen(satirOkumaBuffer) + 1);
        //txt den okunan kelimeyi yeni yere kopyaladım
        strcpy(yerlesimIsimHavuzu[toplamKayitliYerlesim], satirOkumaBuffer);
        toplamKayitliYerlesim++; // bir sonraki isim için indeksi 1 arttırdım
    }
    fclose(dosyaYerlesimler); // dosyayı kapattım
}

// simülasyon bittiğinde memory leak olmaması için her şeyi sırasıyla temizleyen  metodum
void _oyunuBellektenTemizle(Oyun this) {
    if (this != NULL) {
        if (this->sehirler != NULL) {
 // Bellek sızıntısı olmasın diye temizliğe önce şehirlerden başladım ve onların içindeki her şeyi zincirleme olarak sildirdim
            for (int i = 0; i < this->aktifSehirSayisi; i++) {
                this->sehirler[i]->bellektenTemizle(this->sehirler[i]);
            }
     // Şehirlerin içindeki veriler silindikten sonra, şehirleri tutan ana dinamik diziyi serbest bıraktım
            free(this->sehirler);
        }
        
        // Dosyadan okuyup dinamik bellekte sakladığım kişi isimlerini döngüyle tek tek sildim
        for(int i = 0; i < toplamKayitliKisi; i++) free(kisiIsimHavuzu[i]);
        // İçindeki isimler silindikten sonra isimleri tutan ana havuz dizisini sildim
        free(kisiIsimHavuzu);
        
        //  yerleşim yerleri için ayırdığım kelimeleri de sisteme geri verdim
        for(int i = 0; i < toplamKayitliYerlesim; i++) free(yerlesimIsimHavuzu[i]);
        // Yerleşim kelimeleri bitince onların ana havuz dizisini serbest bıraktım.
        free(yerlesimIsimHavuzu);
        
        // İçerideki bütün verileri temizledikten sonra en son adımda oyun nesnesinin kendisini sildim
        free(this);
    }
}

// Girilen sayıyı kurallara göre parçalayıp şehirleri oluşturdum
Sehir _sehirOlusturVeDoldur(int girilenSayi) {
    // Sayının onlar basamağını ilçe, birler basamağını mahalle sayısı olarak aldım
    int ilceSayisi = (girilenSayi / 10) % 10;
    int mahalleSayisi = girilenSayi % 10;

    // Birler basamağı sıfır gelirse kural gereği mahalle sayısını 1 den başlattım
    if (mahalleSayisi == 0) mahalleSayisi = 1; 

    // Mahalle sayısını ilçelere tam bölünene kadar artırdım, 9 u geçerse 1 e döndürdüm 
    if (ilceSayisi > 0) {
        while (mahalleSayisi % ilceSayisi != 0) {
            mahalleSayisi++;
            if (mahalleSayisi > 9) mahalleSayisi = 1;
        }
    } else {
        // İlçe sayısı sıfırsa hata olmaması için her ikisini de 1 olarak belirledim
        ilceSayisi = 1; mahalleSayisi = 1; 
    }

    // Yeni sayılara göre şehrin başlangıç nüfusunu belirledim
    int toplamNufus = (ilceSayisi * 10) + mahalleSayisi;

    // Nüfus mahalleye tam bölünmüyorsa en yakın tam kata yuvarladım
    while (toplamNufus % mahalleSayisi != 0) {
        toplamNufus++;
    }

    // Her mahalleye ve ilçeye düşen kişi ile mahalle sayısını hesapladım
    int herMahalledekiKisiSayisi = toplamNufus / mahalleSayisi;
    int herIlcedekiMahalleSayisi = mahalleSayisi / ilceSayisi;

    // İsim havuzu bittiğinde programın çökmemesi için mod alarak listeyi başa sardım
    Sehir yeniSehir = yeniSehirOlustur(yerlesimIsimHavuzu[(siradakiYerlesimIndeksi++) % toplamKayitliYerlesim], toplamNufus);
    
    // İlçeleri oluşturup içlerine mahalleleri ve kişileri döngüyle yerleştirdim
    for (int i = 0; i < ilceSayisi; i++) {
        Ilce yeniIlce = yeniIlceOlustur(yerlesimIsimHavuzu[(siradakiYerlesimIndeksi++) % toplamKayitliYerlesim], 0);
        int ilceNufusToplami = 0;

        // Burada mahalleler oluşturuluyor
        for (int j = 0; j < herIlcedekiMahalleSayisi; j++) {
            Mahalle yeniMah = yeniMahalleOlustur(yerlesimIsimHavuzu[(siradakiYerlesimIndeksi++) % toplamKayitliYerlesim], herMahalledekiKisiSayisi);
            
            // Burada da kişiler oluşturuluyor ve mahallelere ekleniyor
            for (int k = 0; k < herMahalledekiKisiSayisi; k++) {
                // Kişilerin yaşlarını kurala uygun şekilde 0 ile 50 arasında rastgele belirledim.
                int rastgeleYas = rand() % 51; 
                Kisi yeniKisi = yeniKisiOlustur(kisiIsimHavuzu[(siradakiIsimIndeksi++) % toplamKayitliKisi], rastgeleYas);
                
                // Oluşturduğum  kişiyi ilgili mahalleye ekledim
                yeniMah->kisiEkle(yeniMah, yeniKisi); 
            }
            
            // İçine kişileri yerleştirdiğim mahalleyi de ilçeye bağladım
            yeniIlce->mahalleEkle(yeniIlce, yeniMah);
            ilceNufusToplami += herMahalledekiKisiSayisi;
        }
        yeniIlce->super->nufus = ilceNufusToplami;
        
    // nüfusu tamamlanan ilçeyi şehire ekledim
        yeniSehir->ilceEkle(yeniSehir, yeniIlce);
    }
    
    return yeniSehir;
}

// Her turun sonunda şehir nüfuslarını ekrana yazdıran metodum
void _matrisYazdir(Oyun this) {
    for (int i = 0; i < this->aktifSehirSayisi; i++) {
        printf("[%d]", this->sehirler[i]->super->nufus);
        // Yan yana en fazla 5 şehir yazdırıp ardından alt satıra geçmesini sağladım
        if ((i + 1) % 5 == 0) { 
            printf("\n");
        } else if (i != this->aktifSehirSayisi - 1) {
            printf("-");
        }
    }
    printf("\n\n");
}

// Turlar ilerledikçe mevcut kişilerin yaşlarını ve şehrin nüfusunu artıran metodum
void _turIslemleriniYap(Oyun this) {
    for (int i = 0; i < this->aktifSehirSayisi; i++) {
        Sehir s = this->sehirler[i];  // döngüde sıradaki şehiri geçici değişkene atadım
        int nufus = s->super->nufus;
        
        // Nüfusun son iki basamağını toplayarak nüfus artış katsayısını buldum
        int katsayi = ((nufus % 100) / 10) + (nufus % 10);
        int yeniSehirNufusu = 0;

        for (int j = 0; j < s->ilceSayisi; j++) {
            Ilce ilce = s->ilceler[j];
            int yeniIlceNufusu = 0;

            for (int k = 0; k < ilce->mahalleSayisi; k++) {
                Mahalle mah = ilce->mahalleler[k];
                // diziye yeni kişiler ekleneceği için sadece eski kişileri yaşlandırmak adına eski nüfusu tuttum
                int eskiKisiSayisi = mah->kisiSayisi;
                
                // Yeni nüfus eklenmeden önce mevcut kişilerin yaşını 1 ilerlettim
                for (int p = 0; p < eskiKisiSayisi; p++) {
                    mah->kisiler[p]->yasiIlerlet(mah->kisiler[p]);
                }

                // Katsayı durumuna göre şehre eklenecek yeni kişi sayısını hesapladım.
                int eklenecekKisiSayisi = 0;
                if (katsayi == 0) {
                    // Katsayı sıfır ise kural gereği nüfusu sadece 1 kişi artırdım
                    eklenecekKisiSayisi = 1; 
                } else {
                    // Sadece yeni eklenecek kişi sayısını bulmak için mevcut kişi sayısını çıkardım
                    eklenecekKisiSayisi = (eskiKisiSayisi * katsayi) - eskiKisiSayisi;
                }

                if (eklenecekKisiSayisi > 0) {
       // Hesapladığım artış katsayısına göre yeni kişileri oluşturup tek tek mahalle listesine dahil ettim
                    for (int p = 0; p < eklenecekKisiSayisi; p++) {
                        int rastgeleYas = rand() % 51;
                        Kisi yeniKisi = yeniKisiOlustur(kisiIsimHavuzu[(siradakiIsimIndeksi++) % toplamKayitliKisi], rastgeleYas);
                        mah->kisiEkle(mah, yeniKisi);
                    }
                }
               
                // Mahalledeki nüfus değişimini hiyerarşik olarak en yukarı yani şehire kadar taşıdım
                mah->super->nufus = mah->kisiSayisi;
                yeniIlceNufusu += mah->kisiSayisi;
            }
            ilce->super->nufus = yeniIlceNufusu;
            yeniSehirNufusu += yeniIlceNufusu;
        }
        s->super->nufus = yeniSehirNufusu;
    }
}

void _sehirBolunmeKontrol(Oyun this) {
 // bölünme anında yeni şehirler gelecek bu yüzden döngü için şuanki şehir sayısını tuttum
    int baslangicSehirSayisi = this->aktifSehirSayisi; 
    
    for (int i = 0; i < baslangicSehirSayisi; i++) {
        Sehir eskiSehir = this->sehirler[i];
        
     // Şehrin nüfusu kural sınırına ulaştığında yeni bir şehir oluşturarak bölünme işlemini başlattım
        if (eskiSehir->super->nufus >= 1000) {
            Sehir yeniSehir = yeniSehirOlustur(yerlesimIsimHavuzu[(siradakiYerlesimIndeksi++) % toplamKayitliYerlesim], 0);
            
            // İlçe sayısı birden fazlaysa, ilçeleri iki şehir arasında yarı yarıya paylaştırdım
            if (eskiSehir->ilceSayisi > 1) {
                int yeniSehirIlceSayisi = eskiSehir->ilceSayisi / 2;
                // Tek sayıysa eski şehir 1 fazla alır
                int eskiSehirKalanIlceSayisi = eskiSehir->ilceSayisi - yeniSehirIlceSayisi; 
                
                // oluşan yeni şehrin ilçe sayısını belirledim ve bu ilçeleri tutmak için dinamik dizi oluşturdum
                yeniSehir->ilceSayisi = yeniSehirIlceSayisi;
                yeniSehir->ilceler = (Ilce*)malloc(yeniSehirIlceSayisi * sizeof(Ilce));
                
                // bölünme sonrası Yeni şehrin  ilçelerini eski şehirden buraya aktardım
                for (int j = 0; j < yeniSehirIlceSayisi; j++) {
                    yeniSehir->ilceler[j] = eskiSehir->ilceler[eskiSehirKalanIlceSayisi + j];
                }
                
                // Aktardıktan sonra eski şehrin ilçe dizisini aktarılan kadar daralttım ve bellekte yer açtım
                eskiSehir->ilceSayisi = eskiSehirKalanIlceSayisi;
                eskiSehir->ilceler = (Ilce*)realloc(eskiSehir->ilceler, eskiSehirKalanIlceSayisi * sizeof(Ilce));
            } 
            // İlçe sayısının 1 olması durumunda alt birimlere inerek mahalleleri veya kişileri bölüştürdüm
            else if (eskiSehir->ilceSayisi == 1) {
      // Bölünecek şehrin sadece 1 ilçesi varsa kural gereği bu ilçeyi bölemeyeceğim için yeni şehre de 1 adet boş ilçe açtım         
                Ilce tekIlce = eskiSehir->ilceler[0];
                yeniSehir->ilceSayisi = 1;
                yeniSehir->ilceler = (Ilce*)malloc(sizeof(Ilce));
                yeniSehir->ilceler[0] = yeniIlceOlustur(yerlesimIsimHavuzu[(siradakiYerlesimIndeksi++) % toplamKayitliYerlesim], 0);
                
                if (tekIlce->mahalleSayisi > 1) {
                    // Tek ilçe olduğu için ilçenin içindeki mahalleleri ikiye böldüm
                    int gidenMahalle = tekIlce->mahalleSayisi / 2;
                    int kalanMahalle = tekIlce->mahalleSayisi - gidenMahalle;
                    // Yeni şehrin ilçesine gidecek mahalleler için bellekte yer ayırdım
                    yeniSehir->ilceler[0]->mahalleSayisi = gidenMahalle;
                    yeniSehir->ilceler[0]->mahalleler = (Mahalle*)malloc(gidenMahalle * sizeof(Mahalle));
                    
                    // Eski ilçedeki mahallelerin yarısını yeni şehrin ilçesine kopyaladım
                    for(int m = 0; m < gidenMahalle; m++) {
                        yeniSehir->ilceler[0]->mahalleler[m] = tekIlce->mahalleler[kalanMahalle + m];
                    }
                    // kopyalama bittikten sonra eski ilçenin mahalle dizisini kalan sayı kadar azalttım
                    tekIlce->mahalleSayisi = kalanMahalle;
                    tekIlce->mahalleler = (Mahalle*)realloc(tekIlce->mahalleler, kalanMahalle * sizeof(Mahalle));
                } else if (tekIlce->mahalleSayisi == 1) {
                    // Sadece tek mahalle kalması durumunda kişileri iki şehir arasında paylaştırdım
                    Mahalle tekMah = tekIlce->mahalleler[0];
                    yeniSehir->ilceler[0]->mahalleSayisi = 1;
                    yeniSehir->ilceler[0]->mahalleler = (Mahalle*)malloc(sizeof(Mahalle));
                    yeniSehir->ilceler[0]->mahalleler[0] = yeniMahalleOlustur(yerlesimIsimHavuzu[(siradakiYerlesimIndeksi++) % toplamKayitliYerlesim], 0);
                    
                    int gidenKisi = tekMah->kisiSayisi / 2;
                    int kalanKisi = tekMah->kisiSayisi - gidenKisi;
                    // Yeni oluşan mahallenin kişi kapasitesini ayarlayıp bellekte gereken yeri ayırdım
                    yeniSehir->ilceler[0]->mahalleler[0]->kisiSayisi = gidenKisi;
                    yeniSehir->ilceler[0]->mahalleler[0]->kisiler = (Kisi*)malloc(gidenKisi * sizeof(Kisi));
                    
                    // Kişilerin yarısını yeni mahalleye taşıdım
                    for(int p = 0; p < gidenKisi; p++) {
                        yeniSehir->ilceler[0]->mahalleler[0]->kisiler[p] = tekMah->kisiler[kalanKisi + p];
                    }
                    // Kalan kişiler için eski mahallenin belleğini güncelledim
                    tekMah->kisiSayisi = kalanKisi;
                    tekMah->kisiler = (Kisi*)realloc(tekMah->kisiler, kalanKisi * sizeof(Kisi));
                    
                    // Kişiler bölündükten sonra alt birimlerin güncel nüfuslarını atadım
                    yeniSehir->ilceler[0]->mahalleler[0]->super->nufus = gidenKisi;
                    tekMah->super->nufus = kalanKisi;
                }
                
                // Mahallelerdeki değişime göre ilçelerin toplam nüfusunu güncelledim
                int yIlceNufus = 0; for(int m=0; m<yeniSehir->ilceler[0]->mahalleSayisi; m++) yIlceNufus += yeniSehir->ilceler[0]->mahalleler[m]->super->nufus;
                yeniSehir->ilceler[0]->super->nufus = yIlceNufus;
                
                int eIlceNufus = 0; for(int m=0; m<tekIlce->mahalleSayisi; m++) eIlceNufus += tekIlce->mahalleler[m]->super->nufus;
                tekIlce->super->nufus = eIlceNufus;
            }
            
            // En üst katmanda, bölünme sonrası şehirlerin son nüfuslarını hesaplayıp atadım
            int yeniS_Nufus = 0; for(int j=0; j<yeniSehir->ilceSayisi; j++) yeniS_Nufus += yeniSehir->ilceler[j]->super->nufus;
            yeniSehir->super->nufus = yeniS_Nufus;
            
            int eskiS_Nufus = 0; for(int j=0; j<eskiSehir->ilceSayisi; j++) eskiS_Nufus += eskiSehir->ilceler[j]->super->nufus;
            eskiSehir->super->nufus = eskiS_Nufus;
            
        // Bölünme sonucu oluşan yeni şehri ana listeye eklerken bellek sınırına takılmamak için dizimi dinamik olarak büyüttüm
            this->aktifSehirSayisi++;
            this->sehirler = (Sehir*)realloc(this->sehirler, this->aktifSehirSayisi * sizeof(Sehir));
            this->sehirler[this->aktifSehirSayisi - 1] = yeniSehir;
        }
    }
}

void _simulasyonuBaslat(Oyun this) {
    _txtVerileriniBellegeCek();
    
    int turSayisi; // kullanıcnın girdiği tur sayısnı tutacak olan değişkenim
    printf("Oyunun calisacagi tur sayisini giriniz: ");
    scanf("%d", &turSayisi); // kullanıcıdan tur sayısını aldım
    getchar(); 

    char sayiDizilimi[256];
    printf("Sayilari arasinda bosluk birakarak giriniz (Orn: 18 25 79 43 72 65): ");
    fgets(sayiDizilimi, sizeof(sayiDizilimi), stdin);

    // sabit bir kapasite belirlemek yerine şehirler dizisini dinamik olarak kullanmayı tercih ettim
    char* parcalananSayi = strtok(sayiDizilimi, " \n");
    
    while (parcalananSayi != NULL) {
        int girilenSayi = atoi(parcalananSayi);
        
        // her yeni şehir geldiğinde sehirler dizimi realloc ile bir birim genişlettim
        this->aktifSehirSayisi++;
        this->sehirler = (Sehir*)realloc(this->sehirler, this->aktifSehirSayisi * sizeof(Sehir));
        this->sehirler[this->aktifSehirSayisi - 1] = _sehirOlusturVeDoldur(girilenSayi);
        
        parcalananSayi = strtok(NULL, " \n");
    }

    printf("\n--- ILK DURUM ---\n");
    _matrisYazdir(this);

    // Turları kullanıcıdan aldığım sayı kadar sırasıyla çalıştırdım
    for (int t = 1; t <= turSayisi; t++) {
        _turIslemleriniYap(this);
        _sehirBolunmeKontrol(this);
       
        
        // her tur sonunda ekranı temizleyerek güncel matrisi yazdırdım
        system("cls"); 
        printf("\n--- TUR %d SONU ---\n", t);
        _matrisYazdir(this);
    }

    // Simülasyon bittikten sonra kullanıcının seçim yapacağı son ekranı yazdırdım
    
    printf("\n--- OYUN BITTI: SON DURUM ---\n");
    _matrisYazdir(this);
    
    // Oyun sonunda kullanıcıdan detayını görmek istediği şehrin koordinatlarını aldığım kısım
    int satir, sutun;
    printf("\nDetayini gormek istediginiz sehrin satir indeksini giriniz (0'dan baslar): ");
    scanf("%d", &satir);
    printf("Sutun indeksini giriniz (0'dan baslar): ");
    scanf("%d", &sutun);
    
    // Tampon bellekte kalan alt satır karakterini temizledim
    getchar(); 
    
    // Ekrana 5 erli yazdırdığım için girilen satır ve sütuna göre dizideki gerçek indeksi hesapladım
    int arananIndeks = (satir * 5) + sutun; 
    
    if (arananIndeks < 0 || arananIndeks >= this->aktifSehirSayisi) {
        printf("HATA: Hatali koordinat girdiniz!\n");
    } 
    else {
        Sehir secilen = this->sehirler[arananIndeks];
        printf("\nSehir: %s - Nufus: %d\n", secilen->super->isim, secilen->super->nufus);
        for(int i=0; i<secilen->ilceSayisi; i++) {
            Ilce ilce = secilen->ilceler[i];
            printf("  Ilce: %s - Nufus: %d\n", ilce->super->isim, ilce->super->nufus);
            for(int j=0; j<ilce->mahalleSayisi; j++) {
                Mahalle mah = ilce->mahalleler[j];
                printf("    Mahalle: %s - Nufus: %d\n", mah->super->isim, mah->super->nufus);
                printf("    Kisiler:\n");
                for(int k=0; k<mah->kisiSayisi; k++) {
                    Kisi ks = mah->kisiler[k];
                    // Kişileri istenen formata uygun şekilde alt alta ekrana yazdırdım
                    printf("      %d - %s - %d\n", ks->id, ks->isimSoyisim, ks->yas);
                }
            }
        }
    }
    
    printf("\nProgrami kapatmak icin herhangi bir tusa basiniz...\n");
    getchar();
}

// Oyun nesnesini bellekte oluşturup başlangıç atamalarını yaptığım kurucu metodum
Oyun yeniOyunOlustur() {
    Oyun this = (Oyun)malloc(sizeof(struct OYUN));
    
    this->sehirler = NULL;
    this->aktifSehirSayisi = 0;
    
    this->baslat = &_simulasyonuBaslat;
    this->bellektenTemizle = &_oyunuBellektenTemizle;
    
    return this;
}