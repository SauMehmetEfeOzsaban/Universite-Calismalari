/**
* @file Dugum.hpp
* @description Ağaç yapısında kullanılan ve veri, sağ/sol işaretçileri tutan düğüm sınıfının tanımı.
* @course 1. ÖĞRETİM B GRUBU
* @assignment 2. Ödev
* @date 12.12.2025
* @author Mehmet Efe Özsaban - B241210058 - mehmet.ozsaban@ogr.sakarya.edu.tr
*/

#ifndef DUGUM_HPP
#define DUGUM_HPP

class Dugum {
public:
    int veri;       // Düğümün tuttuğu sayı
    Dugum* sol;     // Sol çocuğa giden işaretçi
    Dugum* sag;     // Sağ çocuğa giden işaretçi

    // Kurucu Fonksiyon 
    Dugum(int veri);
    
    // Yıkıcı Fonksiyon (Destructor) 
    ~Dugum(); 
};

#endif