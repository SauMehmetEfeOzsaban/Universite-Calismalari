/**
* @file Kuyruk.hpp
* @description Altıgen yapısını temsil eden, ağaçları tutan öncelikli kuyruk sınıfının tanımı.
* @course 1. ÖĞRETİM B GRUBU
* @assignment 2. Ödev
* @date 12.12.2025
* @author Mehmet Efe Özsaban - B241210058 - mehmet.ozsaban@ogr.sakarya.edu.tr
**/

#ifndef KUYRUK_HPP
#define KUYRUK_HPP

#include "Agac.hpp"

class Kuyruk {
public:
// Kurucu ve Yıkıcı
    Kuyruk();
    ~Kuyruk();

    void ekle(Agac* veri); // Kuyruğun sonuna ağaç ekler

    Agac* cikar();           // Normal çıkarma işlemi
    Agac* oncelikliCikar();  // Öncelikli çıkarma (Yüksekliği en büyük olana göre çıkarma işlemi)
    bool bosMu();
    bool doluMu(); //Altıgen yapısı gereği kuyrukta en fazla 6 ağaç bulunması için kontrol.
    

    Agac* peek(int index);   // İstenilen indisteki ağaca (silmeden) bakar
    int elemanSayisiGetir();// Anlık eleman sayısını verir

   int temsiliSayiGetir(); // (Kuyruk Başı / Max Öncelik) bölme işlemini yapan fonksiyonum
   void verileriDagit(int* dizi, int boyut); // Başka kuyruktan gelen verileri sırayla ağaçlara dağıtan fonksiyonum

private:
    Agac** veriler; // Ağaç pointerlarını tutan dizi
    int veriSayisi; // Şu an kuyrukta kaç eleman var olduğunu tutan değişkenim
    int kapasite;   
};

#endif