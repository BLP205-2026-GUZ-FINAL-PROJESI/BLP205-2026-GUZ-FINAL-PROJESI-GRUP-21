#include "modul2.h"
#include "modul1.h"   // okuTamSayi() ve okuMetin() yardimci fonksiyonlari icin
#include <iostream>

// Metnin bos veya sadece bosluklardan olusup olusmadigini kontrol eder
static bool metinBosMu(const std::string& metin) {
    for (std::size_t i = 0; i < metin.size(); i++) {
        if (metin[i] != ' ' && metin[i] != '\t' && metin[i] != '\n' && metin[i] != '\r') {
            return false;
        }
    }
    return true;
}

// YIGIN (STACK)

// Yigini baslangicta bos olarak ayarliyoruz
void initStack(StackNode*& top) {
    top = nullptr;
}

// Yiginda hic eleman olup olmadigini kontrol ediyoruz
bool isStackEmpty(const StackNode* top) {
    return top == nullptr;
}

// Bellek sizintisi olmamasi icin tum dugumleri siliyoruz
void clearStack(StackNode*& top) {
    while (top != nullptr) {
        StackNode* temp = top;
        top = top->next;
        delete temp;
    }
}

// Yeni islemi yiginin en ustune ekliyoruz (LIFO) - O(1)
bool pushStack(StackNode*& top, const std::string& aciklama) {
    StackNode* yeniDugum = new StackNode;
    yeniDugum->islemAciklamasi = aciklama;
    yeniDugum->next = top;
    top = yeniDugum;
    return true;
}

// Yigindan cikarmadan en ustteki islemi okuyoruz - O(1)
bool peekStack(const StackNode* top, std::string& outAciklama) {
    if (isStackEmpty(top)) {
        return false;
    }
    outAciklama = top->islemAciklamasi;
    return true;
}

// En ustteki islemi yigindan cikarip bilgisini disari veriyoruz - O(1)
bool popStack(StackNode*& top, std::string& outAciklama) {
    if (isStackEmpty(top)) {
        return false;
    }
    StackNode* silinecek = top;
    outAciklama = silinecek->islemAciklamasi;
    top = top->next;
    delete silinecek;
    return true;
}

// Yigindaki islemleri en yeniden en eskiye yazdiriyoruz - O(n)
void displayStack(const StackNode* top) {
    if (isStackEmpty(top)) {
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

//  KUYRUK (QUEUE)

// Kuyrugu baslangicta bos hale getiriyoruz
void initOgrenciKuyrugu(OgrenciKuyrugu& q) {
    q.front = nullptr;
    q.rear = nullptr;
}

// Kuyrukta bekleyen ogrenci var mi diye bakiyoruz
bool isOgrenciKuyruguBos(const OgrenciKuyrugu& q) {
    return q.front == nullptr;
}

// Kuyruktaki tum dugumleri siliyoruz
void clearOgrenciKuyrugu(OgrenciKuyrugu& q) {
    while (q.front != nullptr) {
        OgrenciNode* silinecek = q.front;
        q.front = q.front->next;
        delete silinecek;
    }
    q.rear = nullptr;
}

// Yeni ogrenciyi kuyrugun sonuna ekliyoruz (FIFO) - rear sayesinde O(1)
bool enqueueOgrenci(OgrenciKuyrugu& q, int ogrenciNo, const std::string& adSoyad, const std::string& kitapAdi) {
    OgrenciNode* yeniDugum = new OgrenciNode;
    yeniDugum->ogrenciNo = ogrenciNo;
    yeniDugum->adSoyad = adSoyad;
    yeniDugum->kitapAdi = kitapAdi;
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

// Sirasi gelen ilk ogrenciyi kuyrugun basindan cikariyoruz - O(1)
bool dequeueOgrenci(OgrenciKuyrugu& q, int& ogrenciNo, std::string& adSoyad, std::string& kitapAdi) {
    if (isOgrenciKuyruguBos(q)) {
        return false;
    }
    OgrenciNode* silinecek = q.front;
    ogrenciNo = silinecek->ogrenciNo;
    adSoyad = silinecek->adSoyad;
    kitapAdi = silinecek->kitapAdi;
    q.front = q.front->next;

    // Son eleman da ciktiysa rear isaretcisini de sifirliyoruz
    if (q.front == nullptr) {
        q.rear = nullptr;
    }
    delete silinecek;
    return true;
}

// Kuyruktan cikarmadan siradaki ilk ogrenciye bakiyoruz - O(1)
bool peekOgrenci(const OgrenciKuyrugu& q, int& ogrenciNo, std::string& adSoyad, std::string& kitapAdi) {
    if (isOgrenciKuyruguBos(q)) {
        return false;
    }
    ogrenciNo = q.front->ogrenciNo;
    adSoyad = q.front->adSoyad;
    kitapAdi = q.front->kitapAdi;
    return true;
}

// Kuyruktaki tum bekleyenleri bastan sona listeliyoruz (FIFO) - O(n)
void displayOgrenciKuyrugu(const OgrenciKuyrugu& q) {
    if (isOgrenciKuyruguBos(q)) {
        std::cout << "Bekleyen ogrenci su an yok.\n";
        return;
    }
    const OgrenciNode* gezici = q.front;
    int sira = 1;
    while (gezici != nullptr) {
        std::cout << sira << ". No: " << gezici->ogrenciNo
                  << " | Ad Soyad: " << gezici->adSoyad
                  << " | Kitap: " << gezici->kitapAdi << "\n";
        gezici = gezici->next;
        sira++;
    }
}

// ORNEK VERI VE TEMIZLIK 

// Test icin ornek ogrenci ve islem verilerini yukluyoruz
void modul2OrnekVeriYukle(StackNode*& stackTop, OgrenciKuyrugu& kuyruk) {
    enqueueOgrenci(kuyruk, 2024001, "Ali Yilmaz", "Veri Yapilari");
    enqueueOgrenci(kuyruk, 2024002, "Ayse Demir", "Algoritmalar");
    enqueueOgrenci(kuyruk, 2024003, "Mehmet Kaya", "C++ Programlama");

    pushStack(stackTop, "Sistem baslatildi");
    pushStack(stackTop, "Ornek ogrenci kayitlari kuyruga eklendi");
    pushStack(stackTop, "Katalog kontrol edildi");
}

// Yigin ve kuyruk icin ayrilan tum bellegi geri veriyoruz
void modul2Temizle(StackNode*& stackTop, OgrenciKuyrugu& kuyruk) {
    clearStack(stackTop);
    clearOgrenciKuyrugu(kuyruk);
}

//  MODUL 2 MENUSU 

void modul2Menu(StackNode*& stackTop, OgrenciKuyrugu& kuyruk) {
    int secim = -1;
    while (secim != 0) {
        std::cout << "\n--- [MODUL 2: YIGIN (STACK) & KUYRUK (QUEUE)] ---\n";
        std::cout << "1. Odunc Sirasina Ogrenci Ekle (Queue - Enqueue)\n";
        std::cout << "2. Siradaki Ogrenciye Kitap Ver ve Cikar (Queue - Dequeue)\n";
        std::cout << "3. Bekleyen Ogrenci Kuyrugunu Listele (FIFO)\n";
        std::cout << "4. Siradaki Ilk Ogrenciyi Gor (Queue - Peek)\n";
        std::cout << "5. Islem Gecmisi Yiginini Goruntule (Stack - LIFO)\n";
        std::cout << "6. En Son Yapilan Islemi Gor (Stack - Peek/Top)\n";
        std::cout << "7. Son Islemi Geri Al / Yigindan Cikar (Stack - Pop/Undo)\n";
        std::cout << "8. Yigina Elle Islem Ekle (Stack - Push)\n";
        std::cout << "0. Ana Menuye Don\n";

        secim = okuTamSayi("Alt Seciminiz: ");

        switch (secim) {
        case 1: {
            int no = okuTamSayi("Ogrenci numarasi: ");
            if (no <= 0) {
                std::cout << "[!] Ogrenci numarasi pozitif bir sayi olmalidir.\n";
                break;
            }
            std::string ad = okuMetin("Ad soyad: ");
            if (metinBosMu(ad)) {
                std::cout << "[!] Ad soyad bos birakilamaz.\n";
                break;
            }
            std::string kitap = okuMetin("Talep edilen kitap: ");
            if (metinBosMu(kitap)) {
                std::cout << "[!] Kitap adi bos birakilamaz.\n";
                break;
            }
            enqueueOgrenci(kuyruk, no, ad, kitap);
            pushStack(stackTop, "Kuyruga eklendi: " + ad + " (" + kitap + ")");
            std::cout << "[+] Ogrenci kuyrugun sonuna eklendi.\n";
            break;
        }
        case 2: {
            int no;
            std::string ad, kitap;
            if (dequeueOgrenci(kuyruk, no, ad, kitap)) {
                pushStack(stackTop, "Kitap verildi: " + ad + " (" + kitap + ")");
                std::cout << "[-] Hizmet verilen ogrenci: " << no << " - " << ad
                          << " | Kitap: " << kitap << "\n";
            }
            else {
                std::cout << "[!] Hizmet verilecek ogrenci yok, kuyruk bos.\n";
            }
            break;
        }
        case 3: {
            std::cout << "\n--- Bekleyen Ogrenci Kuyrugu (FIFO) ---\n";
            displayOgrenciKuyrugu(kuyruk);
            break;
        }
        case 4: {
            int no;
            std::string ad, kitap;
            if (peekOgrenci(kuyruk, no, ad, kitap)) {
                std::cout << "[i] Siradaki ogrenci: " << no << " - " << ad
                          << " | Kitap: " << kitap << "\n";
            }
            else {
                std::cout << "[!] Kuyruk su an bos.\n";
            }
            break;
        }
        case 5: {
            std::cout << "\n--- Islem Gecmisi (LIFO, en yeni en ustte) ---\n";
            displayStack(stackTop);
            break;
        }
        case 6: {
            std::string islem;
            if (peekStack(stackTop, islem)) {
                std::cout << "[i] En ustteki islem: " << islem << "\n";
            }
            else {
                std::cout << "[!] Yigin su an bos.\n";
            }
            break;
        }
        case 7: {
            std::string islem;
            if (popStack(stackTop, islem)) {
                std::cout << "[-] Yigindan cikarilan islem: " << islem << "\n";
            }
            else {
                std::cout << "[!] Cikarilacak islem yok, yigin bos.\n";
            }
            break;
        }
        case 8: {
            std::string islem = okuMetin("Eklenecek islem aciklamasi: ");
            if (metinBosMu(islem)) {
                std::cout << "[!] Islem aciklamasi bos birakilamaz.\n";
                break;
            }
            pushStack(stackTop, islem);
            std::cout << "[+] Islem yigina eklendi.\n";
            break;
        }
        case 0: {
            // Veri silinmez; temizlik program cikisinda modul2Temizle ile yapilir
            std::cout << "Ana menuye donuluyor...\n";
            break;
        }
        default: {
            std::cout << "[!] Gecersiz secim, 0 ile 8 arasinda bir sayi giriniz.\n";
            break;
        }
        }
    }
}
