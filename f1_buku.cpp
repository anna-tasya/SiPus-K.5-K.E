#include <iostream>
#include <iomanip>
#include <cctype>
#include "sipus.h"

const string NAMA_KATEGORI[JML_KATEGORI] = {
    "Pemrograman", "Basis Data", "Jaringan", "Matematika", "Umum"
};

bool formatKodeValid(const string& s, const string& prefix) {
    if (s.size() != prefix.size() + 4) return false;
    if (s.compare(0, prefix.size(), prefix) != 0) return false;
    if (s[prefix.size()] != '-') return false;
    for (size_t i = prefix.size() + 1; i < s.size(); i++)
        if (!isdigit((unsigned char)s[i])) return false;
    return true;
}

void inisialisasi(DaftarBuku& d, int kapasitasAwal) {
    if (kapasitasAwal < 1) kapasitasAwal = 1;
    d.data = new Buku[kapasitasAwal];
    d.n = 0;
    d.kapasitas = kapasitasAwal;
}

void bebaskan(DaftarBuku& d) {
    delete[] d.data;
    d.data = nullptr;
    d.n = 0;
    d.kapasitas = 0;
}

bool tambahBuku(DaftarBuku& d, const Buku& b) {
    if (!formatKodeValid(b.kode, "BK")) return false;
    if (b.judul.empty() || b.kategori < 0 || b.kategori >= JML_KATEGORI
        || b.stok < 0)
        return false;
    if (cariKode(d, b.kode) != nullptr) return false;

    if (d.n == d.kapasitas) {
        int baru = d.kapasitas > 0 ? d.kapasitas * 2 : 4;
        Buku* tmp = new Buku[baru];
        for (int i = 0; i < d.n; i++) tmp[i] = d.data[i];
        delete[] d.data;
        d.data = tmp;
        d.kapasitas = baru;
    }
    d.data[d.n++] = b;
    return true;
}

bool hapusBuku(DaftarBuku& d, const string& kode) {
    int idx = -1;
    for (int i = 0; i < d.n; i++)
        if (d.data[i].kode == kode) { idx = i; break; }
    if (idx < 0) return false;
    for (int i = idx; i < d.n - 1; i++) d.data[i] = d.data[i + 1];
    d.n--;
    return true;
}

DaftarBuku salin(const DaftarBuku& d) {
    DaftarBuku s;
    inisialisasi(s, d.n > 0 ? d.n : 1);
    for (int i = 0; i < d.n; i++) s.data[i] = d.data[i];
    s.n = d.n;
    return s;
}

void cetakHeaderBuku() {
    cout << left << setw(8) << "Kode" << setw(30) << "Judul"
         << setw(20) << "Penulis" << setw(14) << "Kategori"
         << setw(7) << "Tahun" << setw(6) << "Stok" << "Dipinjam\n"
         << string(93, '-') << "\n";
}

void cetakBarisBuku(const Buku& b) {
    cout << left << setw(8) << b.kode << setw(30) << b.judul
         << setw(20) << b.penulis << setw(14) << NAMA_KATEGORI[b.kategori]
         << setw(7) << b.tahun << setw(6) << b.stok
         << b.totalDipinjam << "\n";
}

void tampilBuku(const DaftarBuku& d) {
    if (d.n == 0) {
        cout << ">> Belum ada data buku.\n";
        return;
    }
    cetakHeaderBuku();
    for (int i = 0; i < d.n; i++) cetakBarisBuku(d.data[i]);
    cout << ">> " << d.n << " buku (kapasitas array: " << d.kapasitas << ")\n";
}

static void pilihanKategori() {
    for (int i = 0; i < JML_KATEGORI; i++)
        cout << "   " << (i + 1) << ". " << NAMA_KATEGORI[i] << "\n";
}

static void tambahInteraktif(DaftarBuku& d) {
    Buku b;
    b.kode = bacaKode("Kode buku (BK-xxx)  : ", "BK");
    if (cariKode(d, b.kode) != nullptr) {
        cout << ">> Gagal. Kode " << b.kode << " sudah dipakai.\n";
        return;
    }
    b.judul = bacaTeks("Judul               : ");
    b.penulis = bacaTeks("Penulis             : ");
    pilihanKategori();
    b.kategori = bacaInt("Kategori (1-5)      : ", 1, JML_KATEGORI) - 1;
    b.tahun = bacaInt("Tahun terbit        : ", 1000, 2100);
    b.stok = bacaInt("Jumlah eksemplar   : ", 0, 10000);
    b.totalDipinjam = 0;
    if (tambahBuku(d, b))
        cout << ">> Buku berhasil ditambahkan (isi " << d.n
             << "/" << d.kapasitas << ").\n";
    else
        cout << ">> Gagal menambahkan buku.\n";
}

static void ubahInteraktif(DaftarBuku& d) {
    string kode = bacaKode("Kode buku yang diubah : ", "BK");
    Buku* p = cariKode(d, kode);
    if (p == nullptr) {
        cout << ">> Buku " << kode << " tidak ditemukan.\n";
        return;
    }
    cout << "Data saat ini:\n";
    cetakHeaderBuku();
    cetakBarisBuku(*p);
    cout << "Masukkan data baru:\n";
    p->judul = bacaTeks("Judul               : ");
    p->penulis = bacaTeks("Penulis             : ");
    pilihanKategori();
    p->kategori = bacaInt("Kategori (1-5)      : ", 1, JML_KATEGORI) - 1;
    p->tahun = bacaInt("Tahun terbit        : ", 1000, 2100);
    p->stok = bacaInt("Stok tersedia       : ", 0, 10000);
    cout << ">> Data buku berhasil diubah.\n";
}

static void hapusInteraktif(DaftarBuku& d, const DaftarTransaksi& t) {
    string kode = bacaKode("Kode buku yang dihapus : ", "BK");
    if (cariKode(d, kode) == nullptr) {
        cout << ">> Buku " << kode << " tidak ditemukan.\n";
        return;
    }
    if (bukuSedangDipinjam(t, kode)) {
        cout << ">> Gagal. Buku masih dipinjam, tidak boleh dihapus.\n";
        return;
    }
    if (!bacaYaTidak("Yakin menghapus " + kode + "?")) {
        cout << ">> Penghapusan dibatalkan.\n";
        return;
    }
    if (hapusBuku(d, kode))
        cout << ">> Buku berhasil dihapus.\n";
}

void menuBuku(DaftarBuku& d, const DaftarTransaksi& t) {
    int pilihan;
    do {
        cout << "\n--- Kelola Buku ---\n"
             << "1. Tambah buku\n2. Ubah buku\n3. Hapus buku\n"
             << "4. Tampilkan buku\n0. Kembali\n";
        pilihan = bacaInt("Pilihan: ", 0, 4);
        switch (pilihan) {
            case 1: tambahInteraktif(d); break;
            case 2: ubahInteraktif(d); break;
            case 3: hapusInteraktif(d, t); break;
            case 4: tampilBuku(d); break;
            default: break;
        }
    } while (pilihan != 0);
}