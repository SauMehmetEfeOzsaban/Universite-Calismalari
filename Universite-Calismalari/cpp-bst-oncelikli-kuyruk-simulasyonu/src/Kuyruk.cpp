/**
* @file Kuyruk.cpp
* @description Kuyruğa ağaç ekleme, öncelikli çıkarma, temsili sayı hesaplama ve veri dağıtma işlemlerinin implementasyonu.
* @course 1. ÖĞRETİM B GRUBU
* @assignment 2. Ödev
* @date 12.12.2025
* @author Mehmet Efe Özsaban - B241210058 - mehmet.ozsaban@ogr.sakarya.edu.tr
*/

#include "Kuyruk.hpp"
#include <iostream>

using namespace std;

Kuyruk::Kuyruk() {
    kapasite = 6; // kuyrukta en fazla 6 veri olabilceği için
    veriler = new Agac*[kapasite]; // 6 elemanlık hafıza ayırdım
    veriSayisi = 0;
}

Kuyruk::~Kuyruk() {
    // Kuyruk imha edilirken içindeki tüm ağaçlar da temizlenir bu sayede Memory leak ten kurtuldum
    for (int i = 0; i < veriSayisi; i++) {
        delete veriler[i];
    }
    delete[] veriler;
}

bool Kuyruk::bosMu() { // kuyruk boş mu kontrolü
    return veriSayisi == 0;
}

//Altıgen yapısı gereği kuyrukta en fazla 6 ağaç bulunması için kontrol eden fonksiyonum
bool Kuyruk::doluMu() {
    return veriSayisi >= kapasite;
}

// Eğer kuyrukta yer varsa ekleme yapan fonksiyonum
void Kuyruk::ekle(Agac* veri) {
    if (!doluMu()) {
        veriler[veriSayisi] = veri;
        veriSayisi++;
    }
}

// Kuyruğun en başındaki elemanı çıkaran ve diğerlerini kaydıran fonksiyonum
Agac* Kuyruk::cikar() {
    if (bosMu()) return nullptr;

    Agac* cikacak = veriler[0];

    // Kaydırma işlemi her veriyi bir sola kaydıran fonksiyonum
    for (int i = 0; i < veriSayisi - 1; i++) {
        veriler[i] = veriler[i + 1];
    }
    veriSayisi--;
    return cikacak;
}

// Öncelikli Çıkarma yüksekliği en büyük olan ağaç çıkardan fonksiyonum
Agac* Kuyruk::oncelikliCikar() {
    if (bosMu()) return nullptr;

    //  Önce en yüksek öncelikli yüksekliği fazla olan ağacı buldurdum
    int maxIndex = 0;
    int maxYukseklik = veriler[0]->yukseklik();

    for (int i = 1; i < veriSayisi; i++) {
        int mevcutYukseklik = veriler[i]->yukseklik();
        
        // Eğer daha yüksek bir ağaç bulursak, yeni öncelikli o olur.
        if (mevcutYukseklik > maxYukseklik) {
            maxYukseklik = mevcutYukseklik;
            maxIndex = i;
        }
        // Eğer yükseklikler eşit ise , kuyruk mantığı gereği önde olan indexi küçük olan öncelikli olur
        
    }

    Agac* cikacak = veriler[maxIndex];

    /// Aradan veri çekildiği için boşluğu kaydırdım
    for (int i = maxIndex; i < veriSayisi - 1; i++) {
        veriler[i] = veriler[i + 1];
    }
    veriSayisi--;

    return cikacak;
}

// Belirli bir indisteki elemana erişim için oluşturduğum fonksiyonum
Agac* Kuyruk::peek(int index) {
    if (index >= 0 && index < veriSayisi) {
        return veriler[index];
    }
    return nullptr;
}

int Kuyruk::elemanSayisiGetir() {
    return veriSayisi;

}

// Ekranda gösterilecek sayının hesabı
// hesaplarken kullandığım formül  =  Çıkmak Üzere Olan Kök / En Öncelikli Olan Kök
int Kuyruk::temsiliSayiGetir() {
    if (veriSayisi == 0) 
    return 0; // Kuyruk boşsa 0 dön

    // Kuyruğun başındaki elemanın kökü
    Agac* cikacakAgac = veriler[0];
    int cikacakKok = cikacakAgac->kokVerisiniGetir();

    //  Kuyruktaki en yüksek öncelikli  ağacın kökü
    int maxOncelikKok = veriler[0]->kokVerisiniGetir(); 
    int maxYukseklik = veriler[0]->yukseklik();

    for (int i = 1; i < veriSayisi; i++) {
        int mevcutYukseklik = veriler[i]->yukseklik();
        // Sadece daha büyükse değiştir (Eşitse öndeki önceliklidir kuralı)
        if (mevcutYukseklik > maxYukseklik) {
            maxYukseklik = mevcutYukseklik;
            maxOncelikKok = veriler[i]->kokVerisiniGetir();
        }
    }

    // // payda 0 ise hatayı önlemek için kontrol yapısı oluşturdum
    if (maxOncelikKok == 0) return 0;
    
    return cikacakKok / maxOncelikKok;
}

// Postorder ile gelen düğümleri mevcut ağaçlara dağıtan fonksiyonum

void Kuyruk::verileriDagit(int* dizi, int boyut) {
    if (veriSayisi == 0) return; // Dağıtacak ağaç yoksa işlem yapma

    int agacSirasi = 0; // Her zaman kuyruğun en başındaki ağaçtan başla

    for (int i = 0; i < boyut; i++) {
        // Sıradaki ağaca sayıyı ekle
        veriler[agacSirasi]->ekle(dizi[i]);

        //  Bir sonraki ağaca geç
        agacSirasi++;

        //  Eğer son ağaca geldiysek başa dön
        if (agacSirasi >= veriSayisi) {
            agacSirasi = 0;
        }
    }
}