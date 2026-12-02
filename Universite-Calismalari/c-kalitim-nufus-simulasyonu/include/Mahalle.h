#ifndef MAHALLE_H
#define MAHALLE_H

/** * * @author Mehmet Efe ÖZSABAN - B241210058 - mehmet.ozsaban@ogr.sakarya.edu.tr
* @since 27.04.2026 
* * Yerleşim yapısından kalıtım alan, içerisinde Kisi yapılarını dinamik işaretçi dizisi 
* olarak barındıran ve hiyerarşik nüfus yönetimini sağlayan yerleşim birimi.
* */

#include "Yerlesim.h"
#include "Kisi.h"

// struct ismini her seferinde yazmamak için tip tanımı oluşturdum
typedef struct MAHALLE* Mahalle;

struct MAHALLE {
     
    // kalıtım benzetimi için ortak özellikleri barındıran Yerlesim yapısını 'super' adıyla en başa ekledim
    Yerlesim super;       
    
    // hiyerarşik yapı için mahallede yaşayan insanları 
    //  dinamik bir dizi halinde tutabilmek için bu pointer ı tanımladım
    Kisi* kisiler;        
    
    
// nüfus artışlarında boyutları kontrol edebilmek için kişi sayısını burada tuttum
    int kisiSayisi;       
    
    // Mahalle silinirken önce içindeki kişileri, sonra kendini temizlemesi için 
    // zincirleme bellek temizlik metodumun bağlantısı
    void (*bellektenTemizle)(Mahalle); 

    // Dışarıdan dizime doğrudan müdahale edilmesini engellemek için kişi ekleme metodum
    void (*kisiEkle)(Mahalle, Kisi);
};

// Mahallenin temel verilerini alıp kalıtım zincirini başlatacak kurucu metodum
Mahalle yeniMahalleOlustur(char* isim, int nufus);

#endif