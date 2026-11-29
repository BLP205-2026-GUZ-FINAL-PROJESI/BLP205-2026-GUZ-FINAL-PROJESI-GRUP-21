#include "modul2.h"
#include <iostream>

// Yigini baslangicta bos olarak ayarliyoruz
void initStack(StackNode*& top) {
    top = nullptr;
}

// Yiginda hic eleman olup olmadigini kontrol ediyoruz
bool isStackEmpty(const StackNode* top) {
    return top == nullptr;
}

// Program kapanirken veya sifirlanirken bellekte sizinti kalmamasi icin tum dugumleri temizliyoruz
void clearStack(StackNode*& top) {
    while (top != nullptr) {
        StackNode* temp = top;
        top = top->next;
        delete temp;
    }
}

// Yeni bir islemi yiginin en ustune (LIFO mantigiyla) ekliyoruz
bool pushStack(StackNode*& top, const std::string& aciklama) {
    StackNode* yeniDugum = new StackNode;
    yeniDugum->islemAciklamasi = aciklama;
    yeniDugum->next = top;
    top = yeniDugum;
    return true;
}

// Yigindan cikarmadan sadece en son yapilan islemin ne oldugunu okuyoruz
bool peekStack(const StackNode* top, std::string& outAciklama) {
    if (top == nullptr) {
        return false; // Yigin bossa okunacak bir sey yok
    }
    outAciklama = top->islemAciklamasi;
    return true;
}

// En ustteki islemi yigindan cikarip bilgisini disari aktariyoruz (geri alma mantigi)
bool popStack(StackNode*& top, std::string& outAciklama) {
    if (top == nullptr) {
        return false; // Bos yigindan eleman cikarilamaz
    }
    StackNode* silinecek = top;
    outAciklama = silinecek->islemAciklamasi;
    top = top->next;
    delete silinecek;
    return true;
}

// Yigindaki tum islemleri en yeniden en eskiye dogru ekrana yazdiriyoruz
void displayStack(const StackNode* top) {
    if (top == nullptr) {
        std::cout << "Islem gecmisi su an bos.\n";
        return;
    }

    const StackNode* gezici = top;
    int sira = 1;
    while (gezici != nullptr) {
        std::cout << sira << ". " << gezici->islemAciklamasi << "\n";
        gezici = gezici->next;
        sira++;
    }
}
