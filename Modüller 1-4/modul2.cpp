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

// ==================== KUYRUK (QUEUE - FIFO) ====================

// Kuyrugu baslangicta bos hale getiriyoruz
void initQueue(Queue& q) {
    q.front = nullptr;
    q.rear = nullptr;
}

// Kuyrukta bekleyen eleman var mi diye bakiyoruz
bool isQueueEmpty(const Queue& q) {
    return q.front == nullptr;
}

// Kuyruktaki tum dugumleri sirayla silip bellegi rahat birakiyoruz
void clearQueue(Queue& q) {
    while (q.front != nullptr) {
        QueueNode* silinecek = q.front;
        q.front = q.front->next;
        delete silinecek;
    }
    q.rear = nullptr;
}

// Yeni gelen talebi veya sirayi kuyrugun sonuna ekliyoruz (FIFO)
bool enqueue(Queue& q, const std::string& talep) {
    QueueNode* yeniDugum = new QueueNode;
    yeniDugum->talepBilgisi = talep;
    yeniDugum->next = nullptr;

    if (q.rear == nullptr) {
        // Kuyruk bossa ilk eleman hem bas hem son olur
        q.front = yeniDugum;
        q.rear = yeniDugum;
    }
    else {
        q.rear->next = yeniDugum;
        q.rear = yeniDugum;
    }
    return true;
}

// Sirasi gelen ilk talebi kuyrugun basindan alip cikariyoruz
bool dequeue(Queue& q, std::string& outTalep) {
    if (q.front == nullptr) {
        return false; // Bos kuyruktan eleman cikarilamaz
    }
    QueueNode* silinecek = q.front;
    outTalep = silinecek->talepBilgisi;
    q.front = q.front->next;

    // Son eleman da ciktiysa rear isaretcisini de sifirlamayi unutmuyoruz
    if (q.front == nullptr) {
        q.rear = nullptr;
    }

    delete silinecek;
    return true;
}

// Kuyruktan cikarmadan sirada ilk kimin/hangi talebin olduguna bakiyoruz
bool peekQueue(const Queue& q, std::string& outTalep) {
    if (q.front == nullptr) {
        return false;
    }
    outTalep = q.front->talepBilgisi;
    return true;
}

// Kuyruktaki tum bekleyenleri bastan sona dogru listeliyoruz
void displayQueue(const Queue& q) {
    if (q.front == nullptr) {
        std::cout << "Bekleyen sira/talep su an bos.\n";
        return;
    }

    const QueueNode* gezici = q.front;
    int sira = 1;
    while (gezici != nullptr) {
        std::cout << sira << ". " << gezici->talepBilgisi << "\n";
        gezici = gezici->next;
        sira++;
    }
}
