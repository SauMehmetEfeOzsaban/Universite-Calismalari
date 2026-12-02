/**
* @file Yonetim.cpp
* @description Simülasyonun ana mantığı; dosya işleme, Zig-Zag algoritması ile dağıtım ve animasyonlu ekran gösterimi.
* @course 1. ÖĞRETİM B GRUBU
* @assignment 2. Ödev
* @date 12.12.2025
* @author Mehmet Efe Özsaban - B241210058 - mehmet.ozsaban@ogr.sakarya.edu.tr
*/

#include "Yonetim.hpp"
#include <iostream>
#include <fstream>
#include <sstream> // Metinleri hafizada birlestirmek icin 
#include <iomanip> // Ekranda duzenli sutun yapisi icin (setw)
#include <windows.h> //  system("cls") fonksiyonu icin

using namespace std;

// Kurucu Fonksiyon Baslangic degerlerini atıyor
Yonetim::Yonetim() {
    kuyruklar = nullptr; 
    kuyrukSayisi = 0;
}

// Yikici Fonksiyon program kapanirken bellek temizligi yaptigim yer
Yonetim::~Yonetim() {
    if (kuyruklar) {
        for (int i = 0; i < kuyrukSayisi; i++) {
            delete kuyruklar[i];
        }
        delete[] kuyruklar;
    }
}

// Verilen dosyanin satir sayisini bulup donduren fonksiyonum
int Yonetim::satirSayisiBul(string dosyaAdi) {
    ifstream dosya(dosyaAdi);
    string satir;
    int sayac = 0;
    
    if (dosya.is_open()) {
        while (getline(dosya, satir)) {
            if (!satir.empty()) 
                sayac++;
        }
        dosya.close();
    }
    return sayac;
}

// Dosyayi okuyup kuyruklari ve agaclari olusturan fonksiyonum
void Yonetim::dosyaOku(string dosyaAdi) {
    int toplamSatir = satirSayisiBul(dosyaAdi);
    
    // Her 6 satir 1 altigen (kuyruk) yapisini temsil ettigi icin bolerek sayiyi buldum
    kuyrukSayisi = toplamSatir / 6;
    if (toplamSatir % 6 != 0) {
        kuyrukSayisi++;
    }
    
    // Kuyruk dizisi icin dinamik bellek kısmım
    kuyruklar = new Kuyruk*[kuyrukSayisi];
    for (int i = 0; i < kuyrukSayisi; i++) {
        kuyruklar[i] = new Kuyruk(); 
    }

    // Baslangicta ekranda tum kuyrukları "bos" olarak gosterdiğim kısmım
    ekranaYaz();
    
    cout << "Sistem Baslatiliyor... Veriler Yukleniyor..." << endl;
    Sleep(1000); // Kullanicinin baslangic ekranini gormesi icin kisa bekleme oluşturdum

    ifstream dosya(dosyaAdi);
    string satir;
    int aktifKuyrukIndex = 0;
    int okunanSatirSayisi = 0; 

    
    // çok satirlı veride ekranin donmasini engellemek icin guncelleme sıklığı mantığını kullandım
    // Her 50 satirda bir ekran yenilettim.
    int ekranYenilemeAraligi = 50; 

    if (dosya.is_open()) {
        while (getline(dosya, satir)) {
            if (satir.empty()) continue;

            okunanSatirSayisi++;

            // Dosyadan okunan satirdaki sayilarla yeni bir ağac olusturttum
            Agac* yeniAgac = new Agac();
            stringstream ss(satir);
            int sayi;
            while (ss >> sayi) {
                yeniAgac->ekle(sayi); 
            }

            // Mevcut kuyruk dolduysa yani 6 ağaç oldu ise bir sonraki kuyruğa geçirttim
            if (kuyruklar[aktifKuyrukIndex]->doluMu()) {
                aktifKuyrukIndex++;
            }
            
            // Dizi sınırlarının aşılmaması için kontrolüm
            if (aktifKuyrukIndex < kuyrukSayisi) {
                kuyruklar[aktifKuyrukIndex]->ekle(yeniAgac);
            }

            // Belirlenen sıklıkta ekranı guncelleyerek ilerlemeyi gosterdim
            if (okunanSatirSayisi % ekranYenilemeAraligi == 0) {
                ekranaYaz();
                cout << "Veriler Isleniyor... [" << okunanSatirSayisi << " / " << toplamSatir << "]" << endl;
            }
        }
        dosya.close();
    } 
    else {
        cout << "HATA: Dosya acilamadi!" << endl;
        return;
    }
    
    // Okuma islemi tamamlandiginda son durumu ekrana veren kısmım
    ekranaYaz();
    cout << "\nDosya Okuma Tamamlandi. Toplam Islenen Satir: " << okunanSatirSayisi << endl;
}

// Mevcut durumu ekrana matris formatinda yazdiran fonksiyonum.
// çok satırlı veride donma veya yavaşlama sorunu olmaması icin vey titreme olmaması için cout yerine StringStream kullandım

void Yonetim::ekranaYaz() {
    // Console ekranini temizletiyorm
    system("cls"); 
    
    stringstream ss; 
    ss << endl;
    
    for (int i = 0; i < kuyrukSayisi; i++) {
        
        // Kuyruk bossa "bos" yazdırdım
        if (kuyruklar[i]->bosMu()) {
            ss << setw(5) << "bos" << " ";
        } 
        else {
            // Veri varsa hesaplanan sayiyi yazan kısmım
            int sayi = kuyruklar[i]->temsiliSayiGetir();
            ss << setw(5) << sayi << " ";
        }
        
        // Her satirda 6 adet kuyruk gosterimi icin alt satira geçen kısmım
        if ((i + 1) % 6 == 0) {
            ss << "\n"; 
        }
    }
    ss << endl;

    // Olusturulan tum metin tek seferde ekrana basilir (Titremeyi onler).
    cout << ss.str();
}

// Simulasyonu baslatan ve kullanicidan tur sayisi alan fonksiyonum
void Yonetim::turlariCalistir() {
    int turSayisi;
    cout << "Kac tur oynatilsin?: ";
    cin >> turSayisi;
    
    
    //  cin ile kullanıcıdan bilgiyi aldıktan sonra donguye giriliyor.

    for (int i = 1; i <= turSayisi; i++) {
        
        tekTurCalistir(i); // Tur islemlerini uygulayan fonksiyonu çağırıdm
        ekranaYaz();       // Guncel durumu cizen fonksiyonumu çağırdım
        
        // ekrana tur sayısını yazdıran kısmım
        cout << "\n"; 
        cout << "################################" << endl;
        cout << "#          TUR: " << i << " / " << turSayisi << "          #" << endl;
        cout << "################################" << endl;
    }
    
    cout << "\n--- TURLAR TAMAMLANDI ---\n";
}

// Tek bir turdaki cikarma, transfer ve dagitim islemlerini yoneten fonksiyonum
void Yonetim::tekTurCalistir(int turSayisi) {
    for (int i = 0; i < kuyrukSayisi; i++) {
        
        Agac* cikanAgac = nullptr;

        // Tur sayisinin teklik veya çiftlik durumuna gore cikarma yontemi belirlenir.
        if (turSayisi % 2 != 0) {
            cikanAgac = kuyruklar[i]->cikar(); // Normal Cikarma
        } else {
            cikanAgac = kuyruklar[i]->oncelikliCikar(); // Oncelikli  Cikarma
        }

        // Kuyruk bossa islem yapilmaz ve devam edilir
        if (cikanAgac == nullptr) continue;

        // Cikan agacin yerine kuyrugu fiziksel olarak korumak icin yeni bos bir agac eklediğim kısım 
        // yani altıgeni 6 ya tamamlıyorum tekrardan
        kuyruklar[i]->ekle(new Agac());

        // Cikan agacin verileri postorder sirasiyla aldırttım
        int boyut = cikanAgac->elemanSayisi();
        int* sayilar = new int[boyut];
        int index = 0;
        
        cikanAgac->postorderDiziyeAktar(sayilar, index);
        
        // Zik zak kısmı için yazdığım kodlar
        int hedefIndex = 0;

        // Son kuyruktan en basa döner
        if (i == kuyrukSayisi - 1) {
            hedefIndex = 0; 
        }
        else {
            int satir = i / 6; 
            int sutun = i % 6; 

            // çift satırlar akış şekli için oluşturuduğum yapı
            if (satir % 2 == 0) { 
                if (sutun < 5) hedefIndex = i + 1; 
                else hedefIndex = i + 6;           
            }
            // Tek satirlar akış şekli için oluşturduğum yapı
            else { 
                if (sutun > 0) hedefIndex = i - 1; 
                else hedefIndex = i + 6;           
            }
        }
        
        // Hedef index geçerli ise verileri o kuyruga dagitan kısmım.
        if (hedefIndex < kuyrukSayisi) {
             kuyruklar[hedefIndex]->verileriDagit(sayilar, boyut); 
        }
        
        // Bellek temizligi memory leak ve ram in şişmesini önledim
        delete[] sayilar; 
        delete cikanAgac; 
    }
}