/**
* @file Yonetim.hpp
* @description Dosya okuma, simülasyonu yönetme ve ekrana çizdirme işlemlerini yapan Yönetim sınıfının tanımı.
* @course 1. ÖĞRETİM B GRUBU
* @assignment 2. Ödev
* @date 12.12.2025
* @author Mehmet Efe Özsaban - B241210058 - mehmet.ozsaban@ogr.sakarya.edu.tr 
*/


#ifndef YONETIM_HPP
#define YONETIM_HPP

#include "Kuyruk.hpp"
#include <string>

using namespace std;

class Yonetim {
public:
    Yonetim();
    ~Yonetim(); // Tüm kuyrukları ve belleği temizler

    void dosyaOku(string dosyaAdi); // Dosyayı okur, ağaçları oluşturur ve kuyruklara yerleştiren fonksiyon
    void ekranaYaz();               // Mevcut durumu matris düzeninde satırda 6 tane olacak şekilde ekrana basar.
    
    void turlariCalistir(); // Kullanıcıdan tur sayısını alan ve simülasyonu başlatan fonksiyon

private:
    Kuyruk** kuyruklar; // Kuyrukları tutan dinamik dizi
    int kuyrukSayisi;   // Toplam kaç tane kuyruk olduğunu tutan değişken
    
    // Yardımcı fonksiyonlar
    int satirSayisiBul(string dosyaAdi); // Dosyada kaç satır yani kaç ağaç var olduğunu sayan fonksiyonum

    // Bir turdaki çıkarma, transfer ve ekleme işlemlerini yöneten fonksiyonum
    void tekTurCalistir(int turSayisi); 
};

#endif