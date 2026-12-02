/**
* @file main.cpp
* @description Programın giriş noktası; Yönetim nesnesini oluşturur ve sistemi başlatır.
* @course 1. ÖĞRETİM B GRUBU
* @assignment 2. Ödev
* @date 12.12.2025
* @author Mehmet Efe Özsaban - B241210058 - mehmet.ozsaban@ogr.sakarya.edu.tr
*/

#include <iostream>
#include "Yonetim.hpp"

using namespace std;

int main() {
   
    // Yönetim nesnesini oluşturdum
    // Bu nesne dosya okuma, kuyruk yönetimi, ekran yönetimi için oluşturdum
    Yonetim yonetim;
    
    // verileri dosyadan yüklediğim kısım
    yonetim.dosyaOku("Data.txt");
    
    // Başlangıç durumunu gösterten kısım
    yonetim.ekranaYaz();
    
    // Kullanıcıdan tur sayısını isteyen ve işlemi başlatan kısmım
    yonetim.turlariCalistir();
    
    // Program bitince konsol hemen kapanmasın diye bekletmek için koydum
    system("pause");
    
    return 0;
}