#include <fstream>
#include <sstream>
#include <stdexcept>
#include <iostream>
#include "sipus.h"

static const char* BERKAS_BUKU = "data_buku.txt";
static const char* BERKAS_ANGGOTA = "data_anggota.txt";
static const char* BERKAS_TRANSAKSI = "data_transaksi.txt";

// Memecah baris berpemisah '|' ke dalam f[]; mengembalikan jumlah kolom
static int pecah(const string& baris, string f[], int maks) {
    istringstream ss(baris);
    string kolom;
    int n = 0;
    while (n < maks && getline(ss, kolom, '|')) f[n++] = kolom;
    return n;
}

bool simpanSemua(const DaftarBuku& b, const DaftarAnggota& a,
                 const DaftarTransaksi& t) {
    ofstream fb(BERKAS_BUKU), fa(BERKAS_ANGGOTA), ft(BERKAS_TRANSAKSI);
    if (!fb || !fa || !ft) return false;

    for (int i = 0; i < b.n; i++) {
        const Buku& x = b.data[i];
        fb << x.kode << '|' << x.judul << '|' << x.penulis << '|'
           << x.kategori << '|' << x.tahun << '|' << x.stok << '|'
           << x.totalDipinjam << '\n';
    }
    for (int i = 0; i < a.n; i++) {
        const Anggota& x = a.data[i];
        fa << x.id << '|' << x.nama << '|' << x.prodi << '|'
           << x.sedangPinjam << '\n';
    }
    for (int i = 0; i < t.n; i++) {
        const Transaksi& x = t.data[i];
        ft << x.nomor << '|' << x.idAnggota << '|' << x.kodeBuku << '|'
           << x.tglPinjam.hari << '|' << x.tglPinjam.bulan << '|'
           << x.tglPinjam.tahun << '|' << x.tglKembali.hari << '|'
           << x.tglKembali.bulan << '|' << x.tglKembali.tahun << '|'
           << (x.selesai ? 1 : 0) << '|' << x.denda << '|'
           << x.kategori << '\n';
    }
    return fb.good() && fa.good() && ft.good();
}

bool muatSemua(DaftarBuku& b, DaftarAnggota& a, DaftarTransaksi& t) {
    string baris, f[12];
    int nb = 0, na = 0, nt = 0;

    ifstream fb(BERKAS_BUKU);
    while (fb && getline(fb, baris)) {
        if (pecah(baris, f, 12) != 7) continue;
        try {
            Buku x = {f[0], f[1], f[2], stoi(f[3]), stoi(f[4]),
                      stoi(f[5]), stoi(f[6])};
            if (tambahBuku(b, x)) nb++;
        } catch (const exception&) {
            // baris rusak dilewati
        }
    }

    ifstream fa(BERKAS_ANGGOTA);
    while (fa && getline(fa, baris)) {
        if (pecah(baris, f, 12) != 4) continue;
        try {
            Anggota x = {f[0], f[1], f[2], stoi(f[3])};
            if (tambahAnggota(a, x)) na++;
        } catch (const exception&) {
        }
    }

    ifstream ft(BERKAS_TRANSAKSI);
    while (ft && getline(ft, baris)) {
        if (pecah(baris, f, 12) != 12) continue;
        try {
            Transaksi x;
            x.nomor = stoi(f[0]);
            x.idAnggota = f[1];
            x.kodeBuku = f[2];
            x.tglPinjam = {stoi(f[3]), stoi(f[4]), stoi(f[5])};
            x.tglKembali = {stoi(f[6]), stoi(f[7]), stoi(f[8])};
            x.selesai = stoi(f[9]) != 0;
            x.denda = stoi(f[10]);
            x.kategori = stoi(f[11]);
            if (x.kategori < 0 || x.kategori >= JML_KATEGORI) continue;
            tambahTransaksi(t, x);
            nt++;
        } catch (const exception&) {
        }
    }

    if (nb + na + nt > 0)
        cout << ">> Data dimuat: " << nb << " buku, " << na
             << " anggota, " << nt << " transaksi.\n";
    return true;
}