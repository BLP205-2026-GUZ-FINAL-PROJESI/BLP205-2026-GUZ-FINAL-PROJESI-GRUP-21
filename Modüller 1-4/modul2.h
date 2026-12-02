#ifndef MODUL2_H
#define MODUL2_H

#include <string>

// YIGIN (STACK) 

// Yigin (Stack) yapisinda her bir islemi tutacak dugum yapisi
struct StackNode {
    std::string islemAciklamasi;
    StackNode* next;
};

// Temel yigin fonksiyonlari
void initStack(StackNode*& top);
bool isStackEmpty(const StackNode* top);
void clearStack(StackNode*& top);
bool pushStack(StackNode*& top, const std::string& aciklama);
bool peekStack(const StackNode* top, std::string& outAciklama);
bool popStack(StackNode*& top, std::string& outAciklama);
void displayStack(const StackNode* top);

//  KUYRUK (QUEUE) 

// Odunc kitap bekleyen ogrenciyi tutan kuyruk dugumu
struct OgrenciNode {
    int ogrenciNo;
    std::string adSoyad;
    std::string kitapAdi;
    OgrenciNode* next;
};

// Kuyruk basini (front) ve sonunu (rear) birlikte tutan yapi
struct OgrenciKuyrugu {
    OgrenciNode* front;
    OgrenciNode* rear;
};

// Kuyruk fonksiyonlari
void initOgrenciKuyrugu(OgrenciKuyrugu& q);
bool isOgrenciKuyruguBos(const OgrenciKuyrugu& q);
void clearOgrenciKuyrugu(OgrenciKuyrugu& q);
bool enqueueOgrenci(OgrenciKuyrugu& q, int ogrenciNo, const std::string& adSoyad, const std::string& kitapAdi);
bool dequeueOgrenci(OgrenciKuyrugu& q, int& ogrenciNo, std::string& adSoyad, std::string& kitapAdi);
bool peekOgrenci(const OgrenciKuyrugu& q, int& ogrenciNo, std::string& adSoyad, std::string& kitapAdi);
void displayOgrenciKuyrugu(const OgrenciKuyrugu& q);

// MODUL 2 MENU VE YARDIMCILAR

// Ornek test verilerini yukler (3 ogrenci kuyruga, 3 islem yigina)
void modul2OrnekVeriYukle(StackNode*& stackTop, OgrenciKuyrugu& kuyruk);

// Program cikisinda main tarafindan cagrilir: yigin ve kuyruk belleklerini siler
void modul2Temizle(StackNode*& stackTop, OgrenciKuyrugu& kuyruk);

// Modul 2 alt menusu. Yigin ve kuyruk main'de tanimlanir, referansla gelir.
// Menuden cikmak veriyi silmez.
void modul2Menu(StackNode*& stackTop, OgrenciKuyrugu& kuyruk);

#endif
