#ifndef ILCE_H
#define ILCE_H

/** * * @author Mehmet Efe ÖZSABAN - B241210058 - mehmet.ozsaban@ogr.sakarya.edu.tr
* @since 30.04.2026 
* * Yerleşimden kalıtım alan, bağlı mahalleleri dinamik bellekte yöneten ve 
* simülasyonun orta ölçekli yerleşim birimini temsil eden hiyerarşik yapı.
* */

#include "Yerlesim.h"

// Döngüsel bağımlılık hatasını önlemek için ileri bildirim
typedef struct MAHALLE* Mahalle;

// struct ismini her seferinde yazmamak için tip tanımı oluşturdum
typedef struct ILCE* Ilce;

struct ILCE {
    //  benzetimini sağlamak için Yerlesim yapısını super ile sağladım
    Yerlesim super;        
    
    // İlçeye bağlı mahalleleri dinamik bellekte yönetebilmek için pointer dizisini tanımladım
    Mahalle* mahalleler;   
    
 // Şehir bölünmesi ve bellek alanı sınırı kontrolü sağlamak için mahalle sayısını tutan değişkenim
    int mahalleSayisi;     
    
    // Bellek sızıntısını önlemek için yıkıcı metodumu pointer ile bağladım
    void (*bellektenTemizle)(Ilce);   

    // Dışarıdan doğrudan müdahale edilmesini engellemek için mahalle ekleme metodumun tanımı
    void (*mahalleEkle)(Ilce, Mahalle);
};

// İlçeyi bellekte oluşturup kalıtım zincirini başlatacak olan kurucu metodum
Ilce yeniIlceOlustur(char* isim, int nufus);

#endif