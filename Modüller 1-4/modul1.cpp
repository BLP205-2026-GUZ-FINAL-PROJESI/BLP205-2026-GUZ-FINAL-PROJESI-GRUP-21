// Modul 1 :::: Cift yonlu dogrusal bagli liste (kitap katalogu),
// tek yonlu dairesel bagli liste (duyurular) ve dosya islemleri.

// ********** Dosya revize edildi (30.11.26)... .h ve diger dosyalarla integrasyonu YINE duzeltildi.
// ********* Dosya kismen tamamlandi (30.11.26): araya ekleme, silme, analiz, duyuru ve dosya islemleri eklendi...
// ******** Ya ilahe kuvvetu illahe kuvvetu illa billah... (30.11.26)
// ******* 30.11.26 !!!!!!!!!

#include <iostream>
#include <iomanip>
#include <fstream>
#include <sstream>
#include <string>
#include "modul1.h"
using namespace std;

// Duyuru dugumu: tek yonlu dairesel listede kullanilir
struct Duyuru {
    string metin;
    Duyuru* next;
};

// Listenin ilk ve son dugumu (modul1.h icinde extern olarak bildirildi)
Kitap* kitapBas = NULL;
Kitap* kitapSon = NULL;

// Duyuru listesinde yalnizca son dugum tutulur, ilk dugum her zaman duyuruSon->next olur
Duyuru* duyuruSon = NULL;

// Dosya islemleri icin sabitler: her satir "id|ad|yazar|sayfa" bicimindedir
const string KATALOG_DOSYASI = "katalog.txt";
const char AYIRAC = '|';

// ---> Yardimci fonksiyonlar

// Klavyeden tam sayi okur, gecersiz girdide tekrar sorar
int okuTamSayi(const string& mesaj) {
    string satir;
    int deger;
    while (true) {
        cout << mesaj;
        getline(cin, satir);
        istringstream iss(satir);
        if ((iss >> deger) && (iss >> ws).eof()) {
            return deger;
        }
        cout << "[!] Gecersiz giris, lutfen bir sayi giriniz." << endl;
    }
}

// Klavyeden bos olmayan bir metin okur
string okuMetin(const string& mesaj) {
    string satir;
    while (true) {
        cout << mesaj;
        getline(cin, satir);
        if (!satir.empty()) {
            return satir;
        }
        cout << "[!] Bos giris kabul edilmez." << endl;
    }
}

// Verilen ID'li kitabin dugumunu bulur, yoksa NULL doner
Kitap* kitapBul(int id) {
    Kitap* gezen = kitapBas;
    while (gezen != NULL) {
        if (gezen->id == id) {
            return gezen;
        }
        gezen = gezen->next;
    }
    return NULL;
}

// Verilen ID listede var mi kontrol eder
bool idVarMi(int id) {
    return kitapBul(id) != NULL;
}

// Yeni bir kitap dugumu olusturur, baglantilari NULL baslatir
Kitap* kitapOlustur(int id, const string& ad, const string& yazar, int sayfa) {
    Kitap* yeni = new Kitap;
    yeni->id = id;
    yeni->ad = ad;
    yeni->yazar = yazar;
    yeni->sayfa = sayfa;
    yeni->next = NULL;
    yeni->prev = NULL;
    return yeni;
}

// Eklenecek kitap bilgilerini kontrol eder, hata varsa mesaj yazip false doner
bool kitapBilgisiGecerliMi(int id, const string& ad, const string& yazar, int sayfa) {
    if (id <= 0) {
        cout << "[!] Kitap ID pozitif olmalidir." << endl;
        return false;
    }
    if (idVarMi(id)) {
        cout << "[!] Bu ID zaten kayitli: " << id << endl;
        return false;
    }
    if (sayfa <= 0) {
        cout << "[!] Sayfa sayisi pozitif olmalidir." << endl;
        return false;
    }
    // Ayirac karakteri ad icinde olursa dosyadan okurken alanlar karisir
    if (ad.find(AYIRAC) != string::npos || yazar.find(AYIRAC) != string::npos) {
        cout << "[!] Kitap adi ve yazar adi '" << AYIRAC << "' karakterini icermemelidir." << endl;
        return false;
    }
    return true;
}

// ---> Ekleme ve silme islemlerimizzz

// Kitabi listenin basina ekler, basarili ise true doner
bool kitapBasaEkle(int id, const string& ad, const string& yazar, int sayfa) {
    if (!kitapBilgisiGecerliMi(id, ad, yazar, sayfa)) {
        return false;
    }
    Kitap* yeni = kitapOlustur(id, ad, yazar, sayfa);
    if (kitapBas == NULL) {
        // Liste bos ise yeni dugum hem bas hem son olur
        kitapBas = yeni;
        kitapSon = yeni;
    } else {
        yeni->next = kitapBas;
        kitapBas->prev = yeni;
        kitapBas = yeni;
    }
    return true;
}

// Kitabi listenin sonuna ekler, basarili ise true doner
bool kitapSonaEkle(int id, const string& ad, const string& yazar, int sayfa) {
    if (!kitapBilgisiGecerliMi(id, ad, yazar, sayfa)) {
        return false;
    }
    Kitap* yeni = kitapOlustur(id, ad, yazar, sayfa);
    if (kitapSon == NULL) {
        kitapBas = yeni;
        kitapSon = yeni;
    } else {
        yeni->prev = kitapSon;
        kitapSon->next = yeni;
        kitapSon = yeni;
    }
    return true;
}

// Kitabi hedefId'li kitabin hemen oncesine ekler, basarili ise true doner
bool kitapArayaEkle(int hedefId, int id, const string& ad, const string& yazar, int sayfa) {
    if (kitapBas == NULL) {
        cout << "[!] Katalog bos, hedef kitap bulunamadi." << endl;
        return false;
    }
    Kitap* hedef = kitapBul(hedefId);
    if (hedef == NULL) {
        cout << "[!] Hedef ID bulunamadi: " << hedefId << endl;
        return false;
    }
    if (!kitapBilgisiGecerliMi(id, ad, yazar, sayfa)) {
        return false;
    }
    Kitap* yeni = kitapOlustur(id, ad, yazar, sayfa);
    yeni->next = hedef;
    yeni->prev = hedef->prev;
    if (hedef->prev != NULL) {
        hedef->prev->next = yeni;   // ortaya ekleme = onceki dugum yeniyi gostermeli
    } else {
        kitapBas = yeni;            // hedef ilk dugumdu, yeni dugum yeni bas olur !!!
    }
    hedef->prev = yeni;
    return true;
}

// ID'ye gore kitabi siler, basarili ise true doner
bool kitapSil(int id) {
    if (kitapBas == NULL) {
        cout << "[!] Katalog bos, silinecek kitap yok." << endl;
        return false;
    }
    Kitap* silinecek = kitapBul(id);
    if (silinecek == NULL) {
        cout << "[!] Bu ID ile kayitli kitap bulunamadi: " << id << endl;
        return false;
    }
    // Onceki dugumun next baglantisini duzelt, onceki yoksa bas degisir
    if (silinecek->prev != NULL) {
        silinecek->prev->next = silinecek->next;
    } else {
        kitapBas = silinecek->next;
    }
    // Sonraki dugumun prev baglantisini duzelt, sonraki yoksa son degisir
    if (silinecek->next != NULL) {
        silinecek->next->prev = silinecek->prev;
    } else {
        kitapSon = silinecek->prev;
    }
    delete silinecek;
    return true;
}

// --->  Listeleme islemlerimiz

void kitapYazdir(const Kitap* k) {
    cout << "ID: " << k->id
         << " | Ad: " << k->ad
         << " | Yazar: " << k->yazar
         << " | Sayfa: " << k->sayfa << endl;
}

// next baglantisi ile bastan sona listeler
void kitaplariIleriListele() {
    if (kitapBas == NULL) {
        cout << "[!] Katalog bos, listelenecek kitap yok." << endl;
        return;
    }
    cout << "--- Kitaplar (bastan sona) ---" << endl;
    Kitap* gezen = kitapBas;
    while (gezen != NULL) {
        kitapYazdir(gezen);
        gezen = gezen->next;
    }
}

// prev baglantisi ile sondan basa listeler
void kitaplariGeriListele() {
    if (kitapSon == NULL) {
        cout << "[!] Katalog bos, listelenecek kitap yok." << endl;
        return;
    }
    cout << "--- Kitaplar (sondan basa) ---" << endl;
    Kitap* gezen = kitapSon;
    while (gezen != NULL) {
        kitapYazdir(gezen);
        gezen = gezen->prev;
    }
}

// ---> Bellek temizlememiz (herkese lazim abi)

// Listedeki tum dugumleri delete eder
void kitapListesiniTemizle() {
    Kitap* gezen = kitapBas;
    while (gezen != NULL) {
        Kitap* silinecek = gezen;
        gezen = gezen->next;
        delete silinecek;
    }
    kitapBas = NULL;
    kitapSon = NULL;
}

// ---> Katalog analizimiz (yine herkese lazim)

// Toplam, ortalama, en az ve en cok sayfali kitabi yazdirir, katalog bossa false doner
bool katalogAnalizi() {
    if (kitapBas == NULL) {
        cout << "[!] Katalog bos, analiz yapilamadi." << endl;
        return false;
    }
    int adet = 0;
    long toplamSayfa = 0;
    Kitap* enAz = kitapBas;
    Kitap* enCok = kitapBas;
    for (Kitap* gezen = kitapBas; gezen != NULL; gezen = gezen->next) {
        adet++;
        toplamSayfa += gezen->sayfa;
        if (gezen->sayfa < enAz->sayfa) {
            enAz = gezen;
        }
        if (gezen->sayfa > enCok->sayfa) {
            enCok = gezen;
        }
    }
    double ortalama = static_cast<double>(toplamSayfa) / adet;

    cout << "--- Katalog Analizi ---" << endl;
    cout << "Toplam kitap sayisi : " << adet << endl;
    cout << "Toplam sayfa sayisi : " << toplamSayfa << endl;
    cout << "Ortalama sayfa      : " << fixed << setprecision(2) << ortalama << endl;
    cout << "En az sayfali kitap : ";
    kitapYazdir(enAz);
    cout << "En cok sayfali kitap: ";
    kitapYazdir(enCok);
    return true;
}

// Sayfa sayisi esigi asan kitaplari listeler
void esigiAsanKitaplariListele(int esik) {
    cout << "--- " << esik << " sayfayi asan kitaplar ---" << endl;
    int bulunan = 0;
    for (Kitap* gezen = kitapBas; gezen != NULL; gezen = gezen->next) {
        if (gezen->sayfa > esik) {
            kitapYazdir(gezen);
            bulunan++;
        }
    }
    if (bulunan == 0) {
        cout << "[!] Bu esigi asan kitap yok." << endl;
    }
}

// ---> Duyurular (tek yonlu dairesel bagli liste)

// Duyuruyu listenin sonuna ekler, son dugum her zaman ilk dugumu gosterir
void duyuruEkle(const string& metin) {
    Duyuru* yeni = new Duyuru;
    yeni->metin = metin;
    if (duyuruSon == NULL) {
        yeni->next = yeni;               // tek dugum kendisini gosterir
        duyuruSon = yeni;
    } else {
        yeni->next = duyuruSon->next;    // yeni dugum ilk dugumu gosterir
        duyuruSon->next = yeni;          // eski son dugum yeniyi gosterir
        duyuruSon = yeni;
    }
}

// Baslangic duyurusuna geri donene kadar bir tam tur yazdirir
void duyurulariListele() {
    if (duyuruSon == NULL) {
        cout << "[!] Duyuru panosu bos." << endl;
        return;
    }
    cout << "--- Duyuru Panosu (bir tam tur) ---" << endl;
    Duyuru* baslangic = duyuruSon->next;
    Duyuru* gezen = baslangic;
    int sira = 1;
    do {
        cout << sira << ". " << gezen->metin << endl;
        gezen = gezen->next;
        sira++;
    } while (gezen != baslangic);
    cout << "[i] Tam tur tamamlandi, baslangic duyurusuna donuldu: " << baslangic->metin << endl;
}

// Duyuru dugumlerini delete eder, once halka acilir ki dongu sonsuz surmesin
void duyuruListesiniTemizle() {
    if (duyuruSon == NULL) {
        return;
    }
    Duyuru* gezen = duyuruSon->next;
    duyuruSon->next = NULL;
    while (gezen != NULL) {
        Duyuru* silinecek = gezen;
        gezen = gezen->next;
        delete silinecek;
    }
    duyuruSon = NULL;
}

// ---> Dosya islemleri

// Katalogu "id|ad|yazar|sayfa" satirlari halinde dosyaya yazar, basarili ise true doner
bool katalogDosyayaYaz() {
    if (kitapBas == NULL) {
        cout << "[!] Katalog bos, dosyaya yazilacak kayit yok." << endl;
        return false;
    }
    ofstream dosya(KATALOG_DOSYASI.c_str());
    if (!dosya) {
        cout << "[!] Dosya acilamadi: " << KATALOG_DOSYASI << endl;
        return false;
    }
    int adet = 0;
    for (Kitap* gezen = kitapBas; gezen != NULL; gezen = gezen->next) {
        dosya << gezen->id << AYIRAC << gezen->ad << AYIRAC
              << gezen->yazar << AYIRAC << gezen->sayfa << "\n";
        adet++;
    }
    dosya.close();
    cout << "[+] " << adet << " kitap " << KATALOG_DOSYASI << " dosyasina yazildi." << endl;
    return true;
}

// Bir satiri ayiraca gore dort alana boler, satir bozuksa false doner
bool satirAyir(const string& satir, int& id, string& ad, string& yazar, int& sayfa) {
    istringstream iss(satir);
    string idMetni, sayfaMetni;
    if (!getline(iss, idMetni, AYIRAC)) return false;
    if (!getline(iss, ad, AYIRAC)) return false;
    if (!getline(iss, yazar, AYIRAC)) return false;
    if (!getline(iss, sayfaMetni)) return false;
    try {
        id = stoi(idMetni);
        sayfa = stoi(sayfaMetni);
    } catch (...) {
        return false;
    }
    return true;
}

// Dosyayi yeniden acip satirlari okur ve ekrana yazdirir
void katalogDosyadanOku() {
    ifstream dosya(KATALOG_DOSYASI.c_str());
    if (!dosya) {
        cout << "[!] Dosya bulunamadi: " << KATALOG_DOSYASI << endl;
        return;
    }
    cout << "--- " << KATALOG_DOSYASI << " dosyasindan okunan kayitlar ---" << endl;
    string satir;
    int satirNo = 0;
    int okunan = 0;
    while (getline(dosya, satir)) {
        satirNo++;
        if (satir.empty()) {
            continue;
        }
        int id, sayfa;
        string ad, yazar;
        if (satirAyir(satir, id, ad, yazar, sayfa)) {
            cout << "ID: " << id << " | Ad: " << ad
                 << " | Yazar: " << yazar << " | Sayfa: " << sayfa << endl;
            okunan++;
        } else {
            cout << "[!] " << satirNo << ". satir bozuk, atlandi: " << satir << endl;
        }
    }
    dosya.close();
    cout << "[i] Toplam " << okunan << " kayit okundu." << endl;
}

// ---> Ornek veriler ve menuler cemiyetimiz

// Ornek kitaplari sessizce yukler (ekrana mesaj yazmaz)
void ornekKitaplariYukle() {
    kitapSonaEkle(104, "Isletim Sistemleri", "Zeynep Arslan", 510);
    kitapSonaEkle(101, "Algoritmalar", "Ali Yilmaz", 350);
    kitapSonaEkle(106, "Ag Guvenligi", "Can Ozturk", 230);
    kitapSonaEkle(103, "C++ ile Programlama", "Mehmet Kaya", 280);
    kitapSonaEkle(105, "Veritabani Sistemleri", "Elif Sahin", 460);
    kitapSonaEkle(102, "Veri Yapilari", "Ayse Demir", 420);
}

// Ornek duyurulari yukler
void ornekDuyurulariYukle() {
    duyuruEkle("Kutuphane hafta ici 08.30 ile 22.00 arasinda aciktir.");
    duyuruEkle("Odunc alinan kitaplar 14 gun icinde iade edilmelidir.");
    duyuruEkle("Final haftasinda calisma salonlari uzatilmis saatlerle acik olacaktir.");
}

// Menuden kitap bilgilerini okur
void kitapBilgisiOku(int& id, string& ad, string& yazar, int& sayfa) {
    id = okuTamSayi("Kitap ID: ");
    ad = okuMetin("Kitap adi: ");
    yazar = okuMetin("Yazar adi: ");
    sayfa = okuTamSayi("Sayfa sayisi: ");
}

void kitapBasaEkleMenu() {
    int id, sayfa;
    string ad, yazar;
    kitapBilgisiOku(id, ad, yazar, sayfa);
    if (kitapBasaEkle(id, ad, yazar, sayfa)) {
        cout << "[+] Kitap basa eklendi: ID " << id << endl;
    }
}

void kitapSonaEkleMenu() {
    int id, sayfa;
    string ad, yazar;
    kitapBilgisiOku(id, ad, yazar, sayfa);
    if (kitapSonaEkle(id, ad, yazar, sayfa)) {
        cout << "[+] Kitap sona eklendi: ID " << id << endl;
    }
}

void kitapArayaEkleMenu() {
    if (kitapBas == NULL) {
        cout << "[!] Katalog bos, hedef kitap bulunamadi." << endl;
        return;
    }
    int hedefId = okuTamSayi("Hedef kitap ID (yeni kitap bunun oncesine eklenecek): ");
    // Hedef yoksa diger bilgileri sormadan once uyari verelim
    if (!idVarMi(hedefId)) {
        cout << "[!] Hedef ID bulunamadi: " << hedefId << endl;
        return;
    }
    int id, sayfa;
    string ad, yazar;
    kitapBilgisiOku(id, ad, yazar, sayfa);
    if (kitapArayaEkle(hedefId, id, ad, yazar, sayfa)) {
        cout << "[+] Kitap basariyla ID " << hedefId << " oncesine eklendi: ID " << id << endl;
    }
}

void kitapSilMenu() {
    int id = okuTamSayi("Silinecek kitap ID: ");
    if (kitapSil(id)) {
        cout << "[-] Kitap silindi: ID " << id << endl;
    }
}

void katalogAnaliziMenu() {
    if (!katalogAnalizi()) {
        return;
    }
    int esik = okuTamSayi("Sayfa esigi (bu degeri asan kitaplar listelenecek): ");
    esigiAsanKitaplariListele(esik);
}

// Once dosyaya yazar, yazma basariliysa dosyayi yeniden acip okur
void dosyaIslemiMenu() {
    if (katalogDosyayaYaz()) {
        katalogDosyadanOku();
    }
}

void duyuruMenu() {
    int secim = -1;
    while (secim != 0) {
        cout << endl;
        cout << "--- [DUYURU PANOSU (DAIRESEL LISTE)] ---" << endl;
        cout << "1. Duyuru Ekle" << endl;
        cout << "2. Duyurulari Goruntule (Bir Tam Tur)" << endl;
        cout << "0. Geri Don" << endl;
        secim = okuTamSayi("Seciminiz: ");

        switch (secim) {
            case 1:
                duyuruEkle(okuMetin("Duyuru metni: "));
                cout << "[+] Duyuru eklendi." << endl;
                break;
            case 2: duyurulariListele(); break;
            case 0: break;
            default:
                cout << "[!] Gecersiz secim, 0 ile 2 arasinda bir sayi giriniz." << endl;
        }
    }
}

void modul1Menu() {
    int secim = -1;
    while (secim != 0) {
        cout << endl;
        cout << "--- [MODUL 1: BAGLI LISTELER & DOSYA ISLEMLERI] ---" << endl;
        cout << "1. Kitap Basa Ekle" << endl;
        cout << "2. Kitap Sona Ekle" << endl;
        cout << "3. Kitap Araya Ekle (Hedef ID Oncesine)" << endl;
        cout << "4. Kitap Sil (ID ile)" << endl;
        cout << "5. Kitaplari Bastan Sona Listele" << endl;
        cout << "6. Kitaplari Sondan Basa Listele" << endl;
        cout << "7. Katalog Istatistik Analizi" << endl;
        cout << "8. Duyuru Panosu" << endl;
        cout << "9. Dosyaya Yaz ve Dosyadan Oku" << endl;
        cout << "0. Ana Menuye Don" << endl;
        secim = okuTamSayi("Alt Seciminiz: ");

// Keske hayatta da bazen switch caselesek
        switch (secim) {
            case 1: kitapBasaEkleMenu(); break;
            case 2: kitapSonaEkleMenu(); break;
            case 3: kitapArayaEkleMenu(); break;
            case 4: kitapSilMenu(); break;
            case 5: kitaplariIleriListele(); break;
            case 6: kitaplariGeriListele(); break;
            case 7: katalogAnaliziMenu(); break;
            case 8: duyuruMenu(); break;
            case 9: dosyaIslemiMenu(); break;
            case 0: break;
            default:
                cout << "[!] Gecersiz secim, 0 ile 9 arasinda bir sayi giriniz." << endl;
        }
    }
}

// Fin.