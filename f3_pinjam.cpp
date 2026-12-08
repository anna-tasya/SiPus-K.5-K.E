#include <iostream>
#include "sipus.h"

void inisialisasi(DaftarTransaksi& d, int kapasitasAwal) {
    if (kapasitasAwal < 1) kapasitasAwal = 1;
    d.data = new Transaksi[kapasitasAwal];
    d.n = 0;
    d.kapasitas = kapasitasAwal;
}

void bebaskan(DaftarTransaksi& d) {
    delete[] d.data;
    d.data = nullptr;
    d.n = 0;
    d.kapasitas = 0;
}

void tambahTransaksi(DaftarTransaksi& d, const Transaksi& tr) {
    if (d.n == d.kapasitas) {
        int baru = d.kapasitas > 0 ? d.kapasitas * 2 : 4;
        Transaksi* tmp = new Transaksi[baru];
        for (int i = 0; i < d.n; i++) tmp[i] = d.data[i];
        delete[] d.data;
        d.data = tmp;
        d.kapasitas = baru;
    }
    d.data[d.n++] = tr;
}

bool bukuSedangDipinjam(const DaftarTransaksi& t, const string& kode) {
    for (int i = 0; i < t.n; i++)
        if (!t.data[i].selesai && t.data[i].kodeBuku == kode) return true;
    return false;
}


bool pinjamBuku(DaftarTransaksi& t, DaftarBuku& b,
                DaftarAnggota& a, const string& idAg,
                const string& kodeBk, const Tanggal& tgl) {
    if (!tanggalValid(tgl)) {
        cout << ">> Gagal. Tanggal tidak valid.\n";
        return false;
    }
    Anggota* ag = cariAnggota(a, idAg);
    if (ag == nullptr) {
        cout << ">> Gagal. Anggota " << idAg << " tidak ditemukan.\n";
        return false;
    }
    Buku* bk = cariKode(b, kodeBk);
    if (bk == nullptr) {
        cout << ">> Gagal. Buku " << kodeBk << " tidak ditemukan.\n";
        return false;
    }
    if (bk->stok <= 0) {
        cout << ">> Gagal. Stok buku \"" << bk->judul << "\" habis.\n";
        return false;
    }
    if (ag->sedangPinjam >= MAKS_PINJAM) {
        cout << ">> Gagal. " << ag->nama << " sudah meminjam "
             << MAKS_PINJAM << " buku (batas maksimum).\n";
        return false;
    }

    Transaksi tr;
    tr.nomor = t.n + 1;
    tr.idAnggota = idAg;
    tr.kodeBuku = kodeBk;
    tr.tglPinjam = tgl;
    tr.tglKembali = {0, 0, 0};
    tr.selesai = false;
    tr.denda = 0;
    tr.kategori = bk->kategori;
    tambahTransaksi(t, tr);

    bk->stok--;
    bk->totalDipinjam++;
    ag->sedangPinjam++;

    cout << ">> Berhasil. Nomor transaksi: " << tr.nomor << "\n"
         << ">> Batas kembali: " << formatTanggal(tambahHari(tgl, LAMA_PINJAM))
         << " (" << LAMA_PINJAM << " hari)\n";
    return true;
}

void menuPinjam(DaftarTransaksi& t, DaftarBuku& b, DaftarAnggota& a) {
    cout << "\n--- Pinjam Buku ---\n";
    string id = bacaKode("ID anggota : ", "AG");
    string kode = bacaKode("Kode buku  : ", "BK");
    Tanggal tgl = bacaTanggal("Tanggal (hari bulan tahun) : ");
    pinjamBuku(t, b, a, id, kode, tgl);
}
