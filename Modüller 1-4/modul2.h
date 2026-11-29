#ifndef MODUL2_H
#define MODUL2_H

#include <string>

// Yigin (Stack) yapisinda her bir islemi tutacak dugum yapisi
struct StackNode {
    std::string islemAciklamasi;
    StackNode* next;
};

// Temel yigin baslatma, kontrol ve temizleme fonksiyonlari
void initStack(StackNode*& top);
bool isStackEmpty(const StackNode* top);
void clearStack(StackNode*& top);

// Adim B: Yigina eleman ekleme ve en ustteki elemana goz atma
bool pushStack(StackNode*& top, const std::string& aciklama);
bool peekStack(const StackNode* top, std::string& outAciklama);

// Adim C: Yigindan en ustteki elemani cikarma ve tum yigini listeleme
bool popStack(StackNode*& top, std::string& outAciklama);
void displayStack(const StackNode* top);

#endif
