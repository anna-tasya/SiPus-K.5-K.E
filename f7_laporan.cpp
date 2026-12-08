// laporan.cpp - F7: rekap peminjaman kategori x bulan (array 2D)
#include <iostream>
#include <iomanip>
#include "sipus.h"

// Mengisi rekap[kategori][bulan]; tahun = 0 berarti semua tahun
void isiRekap(const DaftarTransaksi& t, const DaftarBuku&,
              int rekap[][JML_BULAN], int tahun) {
    for (int i = 0; i < JML_KATEGORI; i++)
        for (int j = 0; j < JML_BULAN; j++)
            rekap[i][j] = 0;

    for (int k = 0; k < t.n; k++) {
        const Transaksi& tr = t.data[k];
        if (tahun != 0 && tr.tglPinjam.tahun != tahun) continue;
        if (tr.kategori < 0 || tr.kategori >= JML_KATEGORI) continue;
        if (tr.tglPinjam.bulan < 1 || tr.tglPinjam.bulan > JML_BULAN) continue;
        rekap[tr.kategori][tr.tglPinjam.bulan - 1]++;
    }
}

void tampilRekap(const int rekap[][JML_BULAN],
                 const string namaKategori[]) {
    static const string bulan[JML_BULAN] = {
        "Jan", "Feb", "Mar", "Apr", "Mei", "Jun",
        "Jul", "Agu", "Sep", "Okt", "Nov", "Des"
    };

    cout << left << setw(14) << "Kategori";
    for (int j = 0; j < JML_BULAN; j++) cout << right << setw(5) << bulan[j];
    cout << right << setw(7) << "Total" << "\n";
    cout << string(14 + 5 * JML_BULAN + 7, '-') << "\n";

    int totalKolom[JML_BULAN] = {0};
    int totalBaris = 0, totalSemua = 0;
    int terbanyak = -1, idxPopuler = -1;

    for (int i = 0; i < JML_KATEGORI; i++) {
        totalBaris = 0;
        cout << left << setw(14) << namaKategori[i];
        for (int j = 0; j < JML_BULAN; j++) {
            cout << right << setw(5) << rekap[i][j];
            totalBaris += rekap[i][j];
            totalKolom[j] += rekap[i][j];
        }
        cout << right << setw(7) << totalBaris << "\n";
        totalSemua += totalBaris;
        if (totalBaris > terbanyak) {
            terbanyak = totalBaris;
            idxPopuler = i;
        }
    }

    cout << string(14 + 5 * JML_BULAN + 7, '-') << "\n";
    cout << left << setw(14) << "Total";
    for (int j = 0; j < JML_BULAN; j++) cout << right << setw(5) << totalKolom[j];
    cout << right << setw(7) << totalSemua << "\n";

    if (totalSemua == 0)
        cout << ">> Belum ada data peminjaman pada periode ini.\n";
    else
        cout << ">> Kategori terpopuler: " << namaKategori[idxPopuler]
             << " (" << terbanyak << " peminjaman)\n";
}

void menuLaporan(const DaftarTransaksi& t, const DaftarBuku& b) {
    cout << "\n--- Laporan Bulanan ---\n";
    int tahun = bacaInt("Tahun laporan (2000-2100) : ", 2000, 2100);
    int rekap[JML_KATEGORI][JML_BULAN];
    isiRekap(t, b, rekap, tahun);
    cout << "\nREKAP PEMINJAMAN " << tahun << "\n";
    tampilRekap(rekap, NAMA_KATEGORI);
}