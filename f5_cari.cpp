#include <iostream>
#include "sipus.h"

Buku* cariKode(DaftarBuku& d, const string& kode) {
    for (int i = 0; i < d.n; i++)
        if (d.data[i].kode == kode) return &d.data[i];
    return nullptr;
}

int binarySearchKode(const Buku arr[], int kiri,
                     int kanan, const string& kode) {
    if (kiri > kanan) return -1;
    int tengah = kiri + (kanan - kiri) / 2;
    if (arr[tengah].kode == kode) return tengah;
    if (kode < arr[tengah].kode)
        return binarySearchKode(arr, kiri, tengah - 1, kode);
    return binarySearchKode(arr, tengah + 1, kanan, kode);
}

bool cariKodeBiner(const DaftarBuku& d, const string& kode, Buku& hasil) {
    DaftarBuku s = salin(d);
    urutkanKode(s);
    int pos = binarySearchKode(s.data, 0, s.n - 1, kode);
    if (pos >= 0) hasil = s.data[pos];
    bebaskan(s);
    return pos >= 0;
}

void cariJudul(const DaftarBuku& d, const string& kata) {
    string kecil = keHurufKecil(kata);
    int ditemukan = 0;
    for (int i = 0; i < d.n; i++) {
        if (keHurufKecil(d.data[i].judul).find(kecil) == string::npos)
            continue;
        if (ditemukan == 0) cetakHeaderBuku();
        cetakBarisBuku(d.data[i]);
        ditemukan++;
    }
    if (ditemukan == 0)
        cout << ">> Tidak ada judul yang mengandung \"" << kata << "\".\n";
    else
        cout << ">> " << ditemukan << " buku ditemukan.\n";
}

void menuCari(const DaftarBuku& d) {
    int pilihan;
    do {
        cout << "\n--- Cari Buku ---\n"
             << "1. Berdasarkan potongan judul\n"
             << "2. Berdasarkan kode (binary search)\n0. Kembali\n";
        pilihan = bacaInt("Pilihan: ", 0, 2);
        if (pilihan == 1) {
            string kata = bacaTeks("Kata kunci judul : ");
            cariJudul(d, kata);
        } else if (pilihan == 2) {
            string kode = bacaKode("Kode buku (BK-xxx) : ", "BK");
            Buku hasil;
            if (cariKodeBiner(d, kode, hasil)) {
                cetakHeaderBuku();
                cetakBarisBuku(hasil);
            } else {
                cout << ">> Buku " << kode << " tidak ditemukan.\n";
            }
        }
    } while (pilihan != 0);
}