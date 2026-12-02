#ifndef SEHIR_H
#define SEHIR_H

/** * * @author Mehmet Efe ÖZSABAN - B241210058 - mehmet.ozsaban@ogr.sakarya.edu.tr
* @since 03.05.2026 
* * Yerleşimden kalıtım alan, hiyerarşinin en üst birimi olan ve ilçeleri yöneten, 
* 1000 nüfus eşiğinde bölünme kapasitesine sahip ana yerleşim sınıfı.
* */

#include "Yerlesim.h"

// Derleme hatalarını önlemek amacıyla include yerine ileri bildirim kullandım
typedef struct ILCE* Ilce;

// pointer kullanımını kolaylaştırmak ve
// hep struct yazmamak için yani kod tekrarını önlemek için tip tanımım
typedef struct SEHIR* Sehir;

struct SEHIR {
    // Ortak özellikleri tekrar yazmamak ve kullanmak için Yerlesim yapısından kalıtım aldım
    Yerlesim super;       
    
    // Şehrin içindeki ilçeleri hafızada dinamik olarak tutabilmek için diziyi ekledim
    Ilce* ilceler;        
    
    // bölünme kuralında ilçeleri yarı yarıya paylaştırabilmek için bu değişkeni saklıyorum
    int ilceSayisi;       
    
    // Şehir silinirken altındaki tüm hiyerarşiyi temizleyecek yıkıcı metodumun bağlantısı
    void (*bellektenTemizle)(Sehir);

    // Dışarıdan doğrudan müdahale edilmesini engellemek için ilçe ekleme metodumu tanımladım
    void (*ilceEkle)(Sehir, Ilce);
};

// Şehrin verilerini alıp bellekteki nesnesini oluşturacak kurucu  metodum
Sehir yeniSehirOlustur(char* isim, int nufus);

#endif