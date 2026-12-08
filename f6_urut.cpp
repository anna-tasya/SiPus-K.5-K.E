#include <iostream>
#include "sipus.h"

static bool lebihKecil(const Buku& x, const Buku& y, int kriteria, long& hitung) {
    hitung++;
    switch (kriteria) {
        case URUT_JUDUL:    return keHurufKecil(x.judul) < keHurufKecil(y.judul);
        case URUT_DIPINJAM: return x.totalDipinjam > y.totalDipinjam; // terbanyak dulu
        default:            return x.kode < y.kode;
    }
}

long urutkanSederhana(DaftarBuku& d, int kriteria) {
    long hitung = 0;
    for (int i = 0; i < d.n - 1; i++) {
        int terkecil = i;
        for (int j = i + 1; j < d.n; j++)
            if (lebihKecil(d.data[j], d.data[terkecil], kriteria, hitung))
                terkecil = j;
        if (terkecil != i) {
            Buku tmp = d.data[i];
            d.data[i] = d.data[terkecil];
            d.data[terkecil] = tmp;
        }
    }
    return hitung;
}

static void gabung(Buku a[], Buku tmp[], int kiri, int tengah, int kanan,
                   int kriteria, long& hitung) {
    int i = kiri, j = tengah + 1, p = kiri;
    while (i <= tengah && j <= kanan) {
        if (lebihKecil(a[j], a[i], kriteria, hitung)) tmp[p++] = a[j++];
        else tmp[p++] = a[i++];
    }
    while (i <= tengah) tmp[p++] = a[i++];
    while (j <= kanan) tmp[p++] = a[j++];
    for (p = kiri; p <= kanan; p++) a[p] = tmp[p];
}

static void mergeRekursif(Buku a[], Buku tmp[], int kiri, int kanan,
                          int kriteria, long& hitung) {
    if (kiri >= kanan) return;
    int tengah = kiri + (kanan - kiri) / 2;
    mergeRekursif(a, tmp, kiri, tengah, kriteria, hitung);
    mergeRekursif(a, tmp, tengah + 1, kanan, kriteria, hitung);
    gabung(a, tmp, kiri, tengah, kanan, kriteria, hitung);
}

long urutkanMerge(DaftarBuku& d, int kriteria) {
    long hitung = 0;
    if (d.n < 2) return 0;
    Buku* tmp = new Buku[d.n];
    mergeRekursif(d.data, tmp, 0, d.n - 1, kriteria, hitung);
    delete[] tmp;
    return hitung;
}

void urutkanKode(DaftarBuku& d) {
    urutkanMerge(d, URUT_KODE);
}

void menuUrut(DaftarBuku& d) {
    if (d.n < 2) {
        cout << ">> Data buku kurang dari 2, tidak perlu diurutkan.\n";
        return;
    }
    cout << "\n--- Urutkan Buku ---\n"
         << "1. Berdasarkan kode\n2. Berdasarkan judul\n"
         << "3. Berdasarkan jumlah dipinjam (terbanyak)\n0. Batal\n";
    int kriteria = bacaInt("Pilihan: ", 0, 3);
    if (kriteria == 0) return;

    DaftarBuku salinan = salin(d);
    long cs = urutkanSederhana(salinan, kriteria);
    bebaskan(salinan);
    long cm = urutkanMerge(d, kriteria);

    cout << ">> Buku berhasil diurutkan.\n"
         << ">> Jumlah perbandingan: selection sort = " << cs
         << ", merge sort = " << cm << "\n";
    tampilBuku(d);
}