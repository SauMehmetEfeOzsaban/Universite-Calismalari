/**
* @file Agac.hpp
* @description İkili Arama Ağacı (BST) veri yapısının sınıf tanımı ve fonksiyon prototipleri.
* @course 1. ÖĞRETİM B GRUBU
* @assignment 2. Ödev
* @date 12.12.2025
* @author Mehmet Efe Özsaban - B241210058 - mehmet.ozsaban@ogr.sakarya.edu.tr
*/

#ifndef AGAC_HPP
#define AGAC_HPP

#include "Dugum.hpp"

class Agac {
public:
    
// Kurucu ve Yıkıcı Fonksiyonlarım
    Agac();
    ~Agac();  // Bellek sızıntısını önlemek için düğümleri temizler

    //Ağaç İşlemleri
    void ekle(int veri); // Ağaca veri ekler eşitlik durumunda sola ekler
    int yukseklik(); // Öncelik hesabı için ağacın yüksekliğini döndürür
    bool bosMu();  // Ağacın boş olup olmadığını kontrol eder
    int kokVerisiniGetir(); //Bölme işleminde pay/payda hesabı için kök verisine ihtiyaç duyduğumuz için metodum
    
    
    int elemanSayisi();             // Toplam düğüm sayısını döndüren metodum
    void postorderDiziyeAktar(int* dizi, int& index); // Ağacı Postorder  dolaşıp diziye aktaran fonksiyonum

private:
    Dugum* kok; // Ağacın kök düğümü

    // Özyinelemeli  Yardımcı Fonksiyonlarım ana fonksiyonlar bunları çağırarak işlemleri başlatır
    void ozelEkle(Dugum*& aktif, int veri);

    int ozelYukseklik(Dugum* aktif);

    void ozelSil(Dugum* aktif);
    
    
    int ozelElemanSayisi(Dugum* aktif);
    void ozelPostorderAktar(Dugum* aktif, int* dizi, int& index);
};

#endif