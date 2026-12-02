/**
* @file Agac.cpp
* @description Ağaca veri ekleme, postorder okuma ve silme işlemlerini gerçekleştiren fonksiyonların gövdeleri.
* @course 1. ÖĞRETİM B GRUBU
* @assignment 2. Ödev
* @date 12.12.2025
* @author Mehmet Efe Özsaban - B241210058 - mehmet.ozsaban@ogr.sakarya.edu.tr
*/

#include "Agac.hpp"
#include <iostream>

using namespace std;

// Kurucu kökü güvenli bir şekilde sıfırlar.
Agac::Agac() {
    kok = nullptr; 
}

Agac::~Agac() {   //Ağaç nesnesi silindiğinde tüm düğümleri bellekten temizler.
    ozelSil(kok);
}

// Silme İşlemi için fonksiyonum Postorder mantığıyla siler
void Agac::ozelSil(Dugum* aktif) {
    if (aktif) {
        ozelSil(aktif->sol);
        ozelSil(aktif->sag);
        delete aktif;
    }
}

// ekleme fonksiyonum
void Agac::ekle(int veri) {
    ozelEkle(kok, veri);
}

// Eşit değer gelirse sola ekleyen fonksiyonum
void Agac::ozelEkle(Dugum*& aktif, int veri) {
    if (aktif == nullptr) {
        aktif = new Dugum(veri);  // Yeni düğüm oluştur
    }  
    else if (veri < aktif->veri) {
        ozelEkle(aktif->sol, veri);  // Küçükse sola ekler
    } 
    else if (veri > aktif->veri) {
        ozelEkle(aktif->sag, veri);  // Büyükse sağa ekler
    } 
    else {
        
        ozelEkle(aktif->sol, veri); // eşitlilk durumunda sola ekliyoruz veriyi
    }
}

// Ağacın yüksekliğini hesaplar
int Agac::yukseklik() {
    return ozelYukseklik(kok);
}

// Manuel Yükseklik Hesabı
int Agac::ozelYukseklik(Dugum* aktif) {
    if (aktif == nullptr)
     return 0;
    
    int solYukseklik = ozelYukseklik(aktif->sol);
    int sagYukseklik = ozelYukseklik(aktif->sag);
    
    // Büyük olan yüksekliği alıp 1 ekliyoruz
    if (solYukseklik > sagYukseklik)
        return solYukseklik + 1;
    else
        return sagYukseklik + 1;
}

bool Agac::bosMu() {
    return kok == nullptr;
}

int Agac::elemanSayisi() {
    return ozelElemanSayisi(kok);
}

// Ağaçtaki toplam düğüm sayısını sayar
int Agac::ozelElemanSayisi(Dugum* aktif) {
    if (aktif == nullptr) return 0;
    return 1 + ozelElemanSayisi(aktif->sol) + ozelElemanSayisi(aktif->sag);
}

// Verileri Postorder  sırasıyla diziye doldurur
void Agac::postorderDiziyeAktar(int* dizi, int& index) {
    ozelPostorderAktar(kok, dizi, index);
}


// Ağaç başka bir altıgene taşınırken postorder şeklinde okunup  fonksiyonum
void Agac::ozelPostorderAktar(Dugum* aktif, int* dizi, int& index) {
    if (aktif) {
        ozelPostorderAktar(aktif->sol, dizi, index); // Önce Sol
        ozelPostorderAktar(aktif->sag, dizi, index); // Sonra Sağ
        dizi[index++] = aktif->veri;                 // En son Kök (Yaz ve indexi artır)
    }
}

// Kuyruk hesaplaması için kök verisine güvenli erişim sağlayan fonksiyonum
int Agac::kokVerisiniGetir() {
    if (kok != nullptr)
        return kok->veri;
    return 0; // Eğer ağaç boşsa 0 döndürür 
}