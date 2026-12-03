// Takimimiz icin 1-4 tum moduller eklendi. modul#Menu seklinde herkes kendi modulunu kontrol edebilir.
// Ortak main.cpp dosyasidir. ilk versiyondur. hata ayiklama ilk kez 30.11.26 tarihinde yapilmistir.
// Yanlis atamalar duzenlendi, modul1.cpp ve modul1.h ile sifir bastan yine entegre edildi. modul2, modul3 ve modul4 icin de ayni sekilde entegre edilmistir.
#include <iostream>
#include "modul1.h"
#include "modul2.h"
#include "modul3.h"
#include "modul4.h"
using namespace std;

// Modul 2 icin gerekli degiskenler (main.cpp'de tanimlanir, modul2'ye gonderilir)
static StackNode* stackTop = nullptr;
static OgrenciKuyrugu kuyruk;

// Ornek verileri sessizce yukler, ekrana tek bir bilgi mesaji yazar
void ornekVerileriYukle() {
    ornekKitaplariYukle();
    ornekDuyurulariYukle();
    modul2OrnekVeriYukle(stackTop, kuyruk);   // Modul 2 ornek verileri
    cout << "[OK] Ornek veriler basariyla bellege yuklendi!" << endl;
}

int main() {
    // Modul 2 yapilari baslatilir
    initStack(stackTop);
    initOgrenciKuyrugu(kuyruk);

    ornekVerileriYukle();
    int secim = -1;
    while (secim != 0) {
        cout << endl;
        cout << "=====================================================" << endl;
        cout << " KAMPUS KUTUPHANE VE OGRENCI HIZMETLERI OTOMASYONU" << endl;
        cout << "=====================================================" << endl;
        cout << "[1] MODUL 1: Bagli Listeler ve Dosya Islemleri" << endl;
        cout << "[2] MODUL 2: Yigin ve Kuyruk" << endl;
        cout << "[3] MODUL 3: Siralama ve Arama Algoritmalari" << endl;
        cout << "[4] MODUL 4: Graf ve Rota Analizi" << endl;
        cout << "[0] Bellegi Temizle (delete) ve Cikis" << endl;
        secim = okuTamSayi("Seciminiz: ");
        switch (secim) {
            case 1: modul1Menu(); break;
            case 2: modul2Menu(stackTop, kuyruk); break;   // Parametreler eklendi
            case 3: modul3Menu(); break;
            case 4: modul4Menu(); break;
            case 0:
                break;
            default:
                cout << "[!] Gecersiz secim, 0 ile 4 arasinda bir sayi giriniz." << endl;
        }
    }

    // Modul 2 bellegi temizlenir
    modul2Temizle(stackTop, kuyruk);

    kitapListesiniTemizle();
    duyuruListesiniTemizle();
    cout << "Bellek temizlendi, program kapatildi." << endl;
    return 0;
}