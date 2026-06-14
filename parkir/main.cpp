#include <iostream>
#include <string>
#include <iomanip>
#include <ctime>
#include <sstream>
#include <algorithm>
#include <cmath>
using namespace std;

// -------------------------------------------------------------
//  KONSTANTA & KONFIGURASI
// -------------------------------------------------------------
const int MAX_SLOT = 10;
const double TARIF_MOTOR  = 2000.0;  // per jam
const double TARIF_MOBIL  = 5000.0;  // per jam

// -------------------------------------------------------------
//  STRUCT KENDARAAN
// -------------------------------------------------------------
struct Kendaraan {
    string platNomor;
    string jenisKendaraan;  // motor / mobil 
    int    nomorSlot;
    time_t waktuMasuk;
    time_t waktuKeluar;
    double durasi;
    double biaya;
    double pembayaran;
    double kembalian;
    Kendaraan* next;
};

// -------------------------------------------------------------
//  SLOT PARKIR (Array)
// -------------------------------------------------------------
bool slotTerisi[MAX_SLOT + 1];  // index 1–10

// -------------------------------------------------------------
//  LINKED LIST – Kendaraan Aktif
// -------------------------------------------------------------
Kendaraan* headAktif = NULL;

void pushAktif(Kendaraan* k) {
    k->next = NULL;
    if (!headAktif) { headAktif = k; return; }
    Kendaraan* cur = headAktif;
    while (cur->next) cur = cur->next;
    cur->next = k;
}

void hapusAktif(const string& plat) {
    if (!headAktif) return;
    if (headAktif->platNomor == plat) {
        Kendaraan* tmp = headAktif;
        headAktif = headAktif->next;
        tmp->next = NULL;
        return;
    }
    Kendaraan* cur = headAktif;
    while (cur->next && cur->next->platNomor != plat)
        cur = cur->next;
    if (cur->next) {
        Kendaraan* tmp = cur->next;
        cur->next = tmp->next;
        tmp->next = NULL;
    }
}

// -- Hitung Rekursif --
int hitungAktifRekursif(Kendaraan* cur) {
    if (cur == NULL) return 0;
    return 1 + hitungAktifRekursif(cur->next);
}

int hitungAktif() {
    return hitungAktifRekursif(headAktif);
}

// -- Searching Rekursif --
Kendaraan* cariAktifRekursif(Kendaraan* cur, const string& plat) {
    if (cur == NULL) return NULL;
    if (cur->platNomor == plat) return cur;
    return cariAktifRekursif(cur->next, plat);
}

// -------------------------------------------------------------
//  STACK – Riwayat Kendaraan
// -------------------------------------------------------------
Kendaraan* topRiwayat = NULL;

void pushRiwayat(Kendaraan* k) {
    k->next = topRiwayat;
    topRiwayat = k;
}

// -- Hitung Rekursif --
int hitungRiwayatRekursif(Kendaraan* cur) {
    if (cur == NULL) return 0;
    return 1 + hitungRiwayatRekursif(cur->next);
}

int hitungRiwayat() {
    return hitungRiwayatRekursif(topRiwayat);
}

// -- Cari Riwayat Rekursif --
Kendaraan* cariRiwayatRekursif(Kendaraan* cur, const string& plat) {
    if (cur == NULL) return NULL;
    if (cur->platNomor == plat) return cur;
    return cariRiwayatRekursif(cur->next, plat);
}

// -- Tampil Linked List Rekursif --
void tampilRekursif(Kendaraan* cur, int& nomor) {
    if (cur == NULL) return;
    cout << "  " << left
         << setw(4)  << nomor
         << setw(12) << cur->platNomor
         << setw(10) << cur->jenisKendaraan
         << setw(6)  << cur->nomorSlot;

    char buf[30];
    struct tm* ti = localtime(&cur->waktuMasuk);
    strftime(buf, sizeof(buf), "%d/%m/%Y %H:%M:%S", ti);
    cout << buf << "\n";

    nomor++;
    tampilRekursif(cur->next, nomor);
}

// -------------------------------------------------------------
//  HELPER FUNCTIONS
// -------------------------------------------------------------
string formatWaktu(time_t t) {
    char buf[30];
    struct tm* ti = localtime(&t);
    strftime(buf, sizeof(buf), "%d/%m/%Y %H:%M:%S", ti);
    return string(buf);
}

string toUpper(string s) {
    for (int i = 0; i < (int)s.size(); i++)
        s[i] = toupper((unsigned char)s[i]);
    return s;
}

double hitungTarif(const string& jenis) {
    string j = toUpper(jenis);
    if (j == "MOTOR")  return TARIF_MOTOR;
    if (j == "MOBIL")  return TARIF_MOBIL;
    return TARIF_MOBIL;
}

int cariSlotKosong() {
    for (int i = 1; i <= MAX_SLOT; i++)
        if (!slotTerisi[i]) return i;
    return -1;
}

void garisTebal()  { cout << string(62, '=') << "\n"; }
void garisTipis()  { cout << string(62, '-') << "\n"; }

void headerApp() {
    garisTebal();
    cout << "           SISTEM SMART PARKING\n";
    cout << "           Manajemen Parkir Cerdas\n";
    garisTebal();
}

// -------------------------------------------------------------
//  BUBBLE SORT – Array Pointer Kendaraan
// -------------------------------------------------------------
void bubbleSort(Kendaraan** arr, int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (arr[j]->platNomor > arr[j+1]->platNomor) {
                Kendaraan* tmp = arr[j];
                arr[j]   = arr[j+1];
                arr[j+1] = tmp;
            }
        }
    }
}

// -------------------------------------------------------------
//  TABEL TAMPILAN
// -------------------------------------------------------------
void tampilkanTabelKendaraan(Kendaraan** arr, int n) {
    if (n == 0) { cout << "  (Tidak ada data)\n"; return; }
    cout << "\n";
    cout << "  " << left
         << setw(4)  << "No"
         << setw(12) << "Plat"
         << setw(10) << "Jenis"
         << setw(6)  << "Slot"
         << setw(22) << "Waktu Masuk" << "\n";
    garisTipis();
    for (int i = 0; i < n; i++) {
        cout << "  " << left
             << setw(4)  << (i + 1)
             << setw(12) << arr[i]->platNomor
             << setw(10) << arr[i]->jenisKendaraan
             << setw(6)  << arr[i]->nomorSlot
             << setw(22) << formatWaktu(arr[i]->waktuMasuk) << "\n";
    }
}

void tampilkanTabelRiwayat(Kendaraan** arr, int n) {
    if (n == 0) { cout << "  (Tidak ada data)\n"; return; }
    cout << "\n";
    cout << "  " << left
         << setw(4)  << "No"
         << setw(12) << "Plat"
         << setw(10) << "Jenis"
         << setw(9)  << "Durasi"
         << setw(14) << "Biaya"
         << "Kembalian" << "\n";
    garisTipis();
    for (int i = 0; i < n; i++) {
        cout << "  " << left
             << setw(4)  << (i + 1)
             << setw(12) << arr[i]->platNomor
             << setw(10) << arr[i]->jenisKendaraan
             << setw(9)  << (to_string((int)ceil(arr[i]->durasi)) + " jam")
             << setw(14) << ("Rp " + to_string((int)arr[i]->biaya))
             << ("Rp " + to_string((int)arr[i]->kembalian)) << "\n";
    }
}

// -------------------------------------------------------------
//  MODUL 1 – KENDARAAN MASUK
// -------------------------------------------------------------
void kendaraanMasuk() {
    garisTebal();
    cout << "  [ KENDARAAN MASUK ]\n";
    garisTebal();

    int slot = cariSlotKosong();
    if (slot == -1) {
        cout << "\n  [!] Maaf, parkiran sudah penuh!\n";
        cout << "      Semua " << MAX_SLOT << " slot terisi.\n";
        cout << "\n  Tekan Enter untuk kembali...";
        cin.ignore(); cin.get();
        return;
    }

    string plat, jenis;

    cout << "\n  Masukkan Jenis Kendaraan (Motor/Mobil): ";
    cin >> jenis;
    jenis = toUpper(jenis);

    if (jenis != "MOTOR" && jenis != "MOBIL") {
        cout << "\n  [!] Jenis kendaraan tidak valid!\n";
        cout << "  Tekan Enter untuk kembali...";
        cin.ignore(); cin.get();
        return;
    }

    cout << "  Masukkan Plat Nomor                         : ";
    cin >> plat;
    plat = toUpper(plat);

    // Cek duplikasi – gunakan versi rekursif
    if (cariAktifRekursif(headAktif, plat) != NULL) {
        cout << "\n  [!] Plat " << plat << " sudah ada di dalam parkiran!\n";
        cout << "  Tekan Enter untuk kembali...";
        cin.ignore(); cin.get();
        return;
    }

    Kendaraan* k        = new Kendaraan();
    k->platNomor        = plat;
    k->jenisKendaraan   = jenis;
    k->nomorSlot        = slot;
    k->waktuMasuk       = time(NULL);
    k->waktuKeluar      = 0;
    k->durasi           = 0;
    k->biaya            = 0;
    k->pembayaran       = 0;
    k->kembalian        = 0;
    k->next             = NULL;

    pushAktif(k);
    slotTerisi[slot] = true;

    garisTipis();
    cout << "\n  [v] Kendaraan berhasil masuk!\n\n";
    cout << "  Plat Nomor    : " << plat << "\n";
    cout << "  Jenis         : " << jenis << "\n";
    cout << "  Nomor Slot    : " << slot << "\n";
    cout << "  Waktu Masuk   : " << formatWaktu(k->waktuMasuk) << "\n";
    cout << "  Tarif         : Rp " << fixed << setprecision(0)
         << hitungTarif(jenis) << " / jam\n";
    garisTipis();

    cout << "\n  Tekan Enter untuk kembali...";
    cin.ignore(); cin.get();
}

// -------------------------------------------------------------
//  MODUL 2 – KENDARAAN KELUAR
// -------------------------------------------------------------
void kendaraanKeluar() {
    garisTebal();
    cout << "  [ KENDARAAN KELUAR ]\n";
    garisTebal();

    if (!headAktif) {
        cout << "\n  [!] Tidak ada kendaraan yang sedang parkir.\n";
        cout << "  Tekan Enter untuk kembali...";
        cin.ignore(); cin.get();
        return;
    }

    string plat;
    cout << "\n  Masukkan Plat Nomor Kendaraan: ";
    cin >> plat;
    plat = toUpper(plat);

    // Gunakan searching rekursif
    Kendaraan* k = cariAktifRekursif(headAktif, plat);
    if (k == NULL) {
        cout << "\n  [!] Plat nomor tidak ditemukan!\n";
        cout << "  Tekan Enter untuk kembali...";
        cin.ignore(); cin.get();
        return;
    }

    k->waktuKeluar = time(NULL);
    double detik   = difftime(k->waktuKeluar, k->waktuMasuk);
    k->durasi      = detik / 3600.0;
    if (k->durasi < 1.0) k->durasi = 1.0;
    k->biaya       = ceil(k->durasi) * hitungTarif(k->jenisKendaraan);

    garisTipis();
    cout << "\n  Informasi Kendaraan:\n";
    cout << "  Plat Nomor    : " << k->platNomor << "\n";
    cout << "  Jenis         : " << k->jenisKendaraan << "\n";
    cout << "  Slot          : " << k->nomorSlot << "\n";
    cout << "  Masuk         : " << formatWaktu(k->waktuMasuk) << "\n";
    cout << "  Keluar        : " << formatWaktu(k->waktuKeluar) << "\n";
    cout << "  Durasi        : " << fixed << setprecision(2) << k->durasi << " jam\n";
    cout << "  Total Biaya   : Rp " << fixed << setprecision(0) << k->biaya << "\n";
    garisTipis();

    while (true) {
        cout << "\n  Masukkan Pembayaran: Rp ";
        if (!(cin >> k->pembayaran)) {
            cin.clear(); cin.ignore(1000, '\n');
            cout << "  [!] Input tidak valid!\n";
            continue;
        }
        if (k->pembayaran >= k->biaya) break;
        cout << "  [!] Pembayaran kurang! Kurang Rp "
             << fixed << setprecision(0)
             << (k->biaya - k->pembayaran) << "\n";
    }

    k->kembalian = k->pembayaran - k->biaya;

    cout << "\n  Pembayaran    : Rp " << fixed << setprecision(0) << k->pembayaran << "\n";
    cout << "  Kembalian     : Rp " << fixed << setprecision(0) << k->kembalian   << "\n";
    cout << "\n  [v] Terima kasih! Selamat jalan.\n";

    slotTerisi[k->nomorSlot] = false;
    hapusAktif(plat);
    pushRiwayat(k);

    cout << "\n  Tekan Enter untuk kembali...";
    cin.ignore(); cin.get();
}

// -------------------------------------------------------------
//  MODUL 3 – LIST KENDARAAN AKTIF
// -------------------------------------------------------------
void listKendaraan() {
    while (true) {
        garisTebal();
        cout << "  [ LIST KENDARAAN AKTIF ]\n";
        garisTebal();

        // Hitung rekursif
        int n = hitungAktif();
        cout << "  Total kendaraan parkir: " << n << "\n";

        // Tampil menggunakan rekursif
        if (n > 0) {
            cout << "\n";
            cout << "  " << left
                 << setw(4)  << "No"
                 << setw(12) << "Plat"
                 << setw(10) << "Jenis"
                 << setw(6)  << "Slot"
                 << "Waktu Masuk" << "\n";
            garisTipis();
            int nomor = 1;
            tampilRekursif(headAktif, nomor);
        } else {
            cout << "\n  (Tidak ada kendaraan yang sedang parkir)\n";
        }

        garisTipis();
        cout << "\n  Menu:\n";
        cout << "  1. Cari Kendaraan (Rekursif)\n";
        cout << "  2. Urutkan Kendaraan (Bubble Sort by Plat)\n";
        cout << "  3. Kembali ke Menu Utama\n";
        cout << "\n  Pilihan: ";

        int p;
        if (!(cin >> p)) { cin.clear(); cin.ignore(1000, '\n'); continue; }

        if (p == 1) {
            // Searching rekursif
            string plat;
            cout << "  [Rekursif] Masukkan Plat Kendaraan: ";
            cin >> plat; plat = toUpper(plat);
            Kendaraan* k = cariAktifRekursif(headAktif, plat);
            if (k != NULL) {
                garisTipis();
                cout << "\n  [v] Ditemukan (Rekursif)!\n";
                cout << "  Plat   : " << k->platNomor << "\n";
                cout << "  Jenis  : " << k->jenisKendaraan << "\n";
                cout << "  Slot   : " << k->nomorSlot << "\n";
                cout << "  Masuk  : " << formatWaktu(k->waktuMasuk) << "\n";
            } else {
                cout << "\n  [!] Kendaraan tidak ditemukan!\n";
            }
            cout << "  Tekan Enter..."; cin.ignore(); cin.get();

        } else if (p == 2) {
            // Bubble Sort
            if (n == 0) {
                cout << "\n  [!] Tidak ada data untuk diurutkan.\n";
                cout << "  Tekan Enter..."; cin.ignore(); cin.get();
                continue;
            }
            Kendaraan** arr = new Kendaraan*[n];
            Kendaraan* cur = headAktif;
            for (int i = 0; i < n; i++) { arr[i] = cur; cur = cur->next; }
            bubbleSort(arr, n);
            cout << "\n  [v] Data diurutkan berdasarkan Plat Nomor (A-Z):\n";
            tampilkanTabelKendaraan(arr, n);
            delete[] arr;
            cout << "\n  Tekan Enter..."; cin.ignore(); cin.get();

        } else {
            break;
        }
    }
}

// -------------------------------------------------------------
//  MODUL 4 – LIST RIWAYAT KENDARAAN
// -------------------------------------------------------------
void listRiwayat() {
    while (true) {
        garisTebal();
        cout << "  [ LIST RIWAYAT KENDARAAN ]\n";
        garisTebal();

        // Hitung rekursif
        int n = hitungRiwayat();
        cout << "  Total riwayat: " << n << "\n";

        // Salin ke array untuk ditampilkan/diurutkan
        Kendaraan** arr = new Kendaraan*[n == 0 ? 1 : n];
        Kendaraan* cur = topRiwayat;
        for (int i = 0; i < n; i++) { arr[i] = cur; cur = cur->next; }

        tampilkanTabelRiwayat(arr, n);

        garisTipis();
        cout << "\n  Menu:\n";
        cout << "  1. Cari Riwayat (Rekursif)\n";
        cout << "  2. Urutkan Riwayat (Bubble Sort by Plat)\n";
        cout << "  3. Kembali ke Menu Utama\n";
        cout << "\n  Pilihan: ";

        int p;
        if (!(cin >> p)) { cin.clear(); cin.ignore(1000, '\n'); delete[] arr; continue; }

        if (p == 1) {
            // Searching rekursif di linked list riwayat
            string plat;
            cout << "  [Rekursif] Masukkan Plat Kendaraan: ";
            cin >> plat; plat = toUpper(plat);
            Kendaraan* k = cariRiwayatRekursif(topRiwayat, plat);
            if (k != NULL) {
                garisTipis();
                cout << "\n  [v] Riwayat Ditemukan (Rekursif)!\n";
                cout << "  Plat       : " << k->platNomor << "\n";
                cout << "  Jenis      : " << k->jenisKendaraan << "\n";
                cout << "  Masuk      : " << formatWaktu(k->waktuMasuk) << "\n";
                cout << "  Keluar     : " << formatWaktu(k->waktuKeluar) << "\n";
                cout << "  Durasi     : " << fixed << setprecision(2) << k->durasi << " jam\n";
                cout << "  Biaya      : Rp " << fixed << setprecision(0) << k->biaya << "\n";
                cout << "  Pembayaran : Rp " << k->pembayaran << "\n";
                cout << "  Kembalian  : Rp " << k->kembalian << "\n";
            } else {
                cout << "\n  [!] Riwayat tidak ditemukan!\n";
            }
            cout << "  Tekan Enter..."; cin.ignore(); cin.get();

        } else if (p == 2) {
            if (n == 0) {
                cout << "\n  [!] Tidak ada data untuk diurutkan.\n";
                cout << "  Tekan Enter..."; cin.ignore(); cin.get();
                delete[] arr;
                continue;
            }
            bubbleSort(arr, n);
            cout << "\n  [v] Riwayat diurutkan berdasarkan Plat Nomor (A-Z):\n";
            tampilkanTabelRiwayat(arr, n);
            cout << "\n  Tekan Enter..."; cin.ignore(); cin.get();

        } else {
            delete[] arr;
            break;
        }
        delete[] arr;
    }
}

// -------------------------------------------------------------
//  MODUL 5 – STATUS SLOT PARKIR
// -------------------------------------------------------------
void tampilkanSlotParkir() {
    garisTebal();
    cout << "  [ STATUS SLOT PARKIR ]\n";
    garisTebal();

    int kosong = 0, terisi = 0;
    for (int i = 1; i <= MAX_SLOT; i++) {
        if (slotTerisi[i]) terisi++; else kosong++;
    }

    cout << "\n  Total Slot    : " << MAX_SLOT << "\n";
    cout << "  Slot Terisi   : " << terisi << "\n";
    cout << "  Slot Kosong   : " << kosong << "\n\n";

    garisTipis();
    cout << "  No | Status       | Kendaraan\n";
    garisTipis();

    for (int i = 1; i <= MAX_SLOT; i++) {
        cout << "  " << setw(2) << i << " | ";
        if (slotTerisi[i]) {
            Kendaraan* cur = headAktif;
            string plat = "-", jenis = "-";
            while (cur) {
                if (cur->nomorSlot == i) {
                    plat  = cur->platNomor;
                    jenis = cur->jenisKendaraan;
                    break;
                }
                cur = cur->next;
            }
            cout << left << setw(13) << "[TERISI]"
                 << plat << " (" << jenis << ")\n";
        } else {
            cout << left << setw(13) << "[KOSONG]" << "-\n";
        }
    }
    garisTipis();

    cout << "\n  Tekan Enter untuk kembali...";
    cin.ignore(); cin.get();
}

// -------------------------------------------------------------
//  MAIN – MENU UTAMA
// -------------------------------------------------------------
int main() {
    // Inisialisasi array slot
    for (int i = 0; i <= MAX_SLOT; i++) slotTerisi[i] = false;

    while (true) {
        headerApp();
        cout << "\n  MENU UTAMA:\n\n";
        cout << "  1. Kendaraan Masuk\n";
        cout << "  2. Kendaraan Keluar\n";
        cout << "  3. List Kendaraan Aktif\n";
        cout << "  4. List Riwayat Kendaraan\n";
        cout << "  5. Status Slot Parkir\n";
        cout << "  0. Keluar Program\n";
        garisTebal();
        cout << "  Pilihan: ";

        int pilihan;
        if (!(cin >> pilihan)) {
            cin.clear();
            cin.ignore(1000, '\n');
            continue;
        }

        switch (pilihan) {
            case 1: kendaraanMasuk();      break;
            case 2: kendaraanKeluar();     break;
            case 3: listKendaraan();       break;
            case 4: listRiwayat();         break;
            case 5: tampilkanSlotParkir(); break;
            case 0:
                cout << "\n  Terima kasih! Program selesai.\n\n";
                return 0;
            default:
                cout << "\n  [!] Pilihan tidak valid!\n";
                cout << "  Tekan Enter...";
                cin.ignore(); cin.get();
        }
    }
    return 0;
}