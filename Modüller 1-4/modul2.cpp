#include "modul2.h"

void initStack(StackNode*& top) {
    top = nullptr;
}

bool isStackEmpty(const StackNode* top) {
    return top == nullptr;
}

void clearStack(StackNode*& top) {
    while (top != nullptr) {
        StackNode* temp = top;
        top = top->next;
        delete temp;
    }
}

bool pushStack(StackNode*& top, const std::string& islemAciklamasi) {
    StackNode* yeniDugum = new StackNode;
    yeniDugum->islemAciklamasi = islemAciklamasi;
    yeniDugum->next = top;
    top = yeniDugum;
    return true;
}

bool peekStack(const StackNode* top, std::string& outAciklama) {
    if (top == nullptr) {
        return false;
    }
    outAciklama = top->islemAciklamasi;
    return true;
}
