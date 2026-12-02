/**
* @file Dugum.cpp
* @description Düğüm sınıfının kurucu ve yıkıcı fonksiyonlarının gövdeleri.
* @course 1. ÖĞRETİM B GRUBU
* @assignment 2. Ödev
* @date 12.12.2025
* @author Mehmet Efe Özsaban - B241210058 - mehmet.ozsaban@ogr.sakarya.edu.tr
*/

#include "Dugum.hpp"

// Kurucu Fonksiyonum Veriyi atar, çocukları nullptr yapıyor.
Dugum::Dugum(int veri) {
    this->veri = veri;
    this->sol = nullptr; 
    this->sag = nullptr;
}

Dugum::~Dugum() {
    
}