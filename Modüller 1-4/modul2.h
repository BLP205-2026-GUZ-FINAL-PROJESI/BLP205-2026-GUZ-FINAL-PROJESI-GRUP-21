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
// Kuyruk (Queue - FIFO) yapisinda her bir sirayi/talebi tutacak dugum yapisi
struct QueueNode {
    std::string talepBilgisi;
    QueueNode* next;
};

// Kuyruk basini (front) ve sonunu (rear) birlikte tutan yapi
struct Queue {
    QueueNode* front;
    QueueNode* rear;
};

// --- Kuyruk (Queue) Fonksiyonlari ---
void initQueue(Queue& q);
bool isQueueEmpty(const Queue& q);
void clearQueue(Queue& q);
bool enqueue(Queue& q, const std::string& talep);
bool dequeue(Queue& q, std::string& outTalep);
bool peekQueue(const Queue& q, std::string& outTalep);
void displayQueue(const Queue& q);
#include "modul1.h"

// Modul 2 Ana Menusu
void modul2Menu();
 #endif
