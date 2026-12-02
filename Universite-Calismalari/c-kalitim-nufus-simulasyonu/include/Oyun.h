#ifndef OYUN_H
#define OYUN_H

/** * * @author Mehmet Efe ÖZSABAN - B241210058 - mehmet.ozsaban@ogr.sakarya.edu.tr
* @since 05.05.2026 
* * Simülasyonun tüm akışını,  nüfus artış ve bölünme algoritmalarını 
* ve veri okuma işlemlerini yürüten ana yönetim sınıfı.
* */

#include "Sehir.h"

//struct yapısına tip tanımı ekledim amacım pointer kullanımını kolaylaştırmak 
typedef struct OYUN* Oyun;

struct OYUN {
    // Şehir sayısı bölünmelerle artacağı için kapasiteyi dinamik diziyle yönetmeyi tercih ettim
    Sehir* sehirler;        
    
    // Ekrana yazdırma ve döngü limitlerinde güncel şehir sayısını takip etmek için ekledim
    int aktifSehirSayisi;   
    
    
    void (*baslat)(Oyun);   
    
    // Program bitiminde tüm hiyerarşiyi sıfırlayacak  bellek temizleme bağlaması
    void (*bellektenTemizle)(Oyun); 
};

// Oyun nesnesini bellekte ayağa kaldırıp temel metodları bağlayacak kurucu metodum
Oyun yeniOyunOlustur();

#endif