#include <iostream>
#include <iomanip>
#include "sipus.h"

void inisialisasi(DaftarAnggota& d, int kapasitasAwal) {
    if (kapasitasAwal < 1) kapasitasAwal = 1;
    d.data = new Anggota[kapasitasAwal];
    d.n = 0;
    d.kapasitas = kapasitasAwal;
}

void bebaskan(DaftarAnggota& d) {
    delete[] d.data;
    d.data = nullptr;
    d.n = 0;
    d.kapasitas = 0;
}

Anggota* cariAnggota(DaftarAnggota& d, const string& id) {
    for (int i = 0; i < d.n; i++)
        if (d.data[i].id == id) return &d.data[i];
    return nullptr;
}

const Anggota* cariAnggota(const DaftarAnggota& d, const string& id) {
    for (int i = 0; i < d.n; i++)
        if (d.data[i].id == id) return &d.data[i];
    return nullptr;
}

bool tambahAnggota(DaftarAnggota& d, const Anggota& a) {
    if (!formatKodeValid(a.id, "AG")) return false;
    if (a.nama.empty() || a.sedangPinjam < 0 || a.sedangPinjam > MAKS_PINJAM)
        return false;
    if (cariAnggota(d, a.id) != nullptr) return false;

    if (d.n == d.kapasitas) {
        int baru = d.kapasitas > 0 ? d.kapasitas * 2 : 4;
        Anggota* tmp = new Anggota[baru];
        for (int i = 0; i < d.n; i++) tmp[i] = d.data[i];
        delete[] d.data;
        d.data = tmp;
        d.kapasitas = baru;
    }
    d.data[d.n++] = a;
    return true;
}

static void cetakHeaderAnggota() {
    cout << left << setw(8) << "ID" << setw(26) << "Nama"
         << setw(24) << "Prodi" << "Sedang Pinjam\n"
         << string(70, '-') << "\n";
}

static void cetakBarisAnggota(const Anggota& a) {
    cout << left << setw(8) << a.id << setw(26) << a.nama
         << setw(24) << a.prodi << a.sedangPinjam << "\n";
}

void tampilAnggota(const DaftarAnggota& d) {
    if (d.n == 0) {
        cout << ">> Belum ada data anggota.\n";
        return;
    }
    cetakHeaderAnggota();
    for (int i = 0; i < d.n; i++) cetakBarisAnggota(d.data[i]);
    cout << ">> " << d.n << " anggota (kapasitas array: " << d.kapasitas << ")\n";
}

static void tambahInteraktif(DaftarAnggota& d) {
    Anggota a;
    a.id = bacaKode("ID anggota (AG-xxx) : ", "AG");
    if (cariAnggota(d, a.id) != nullptr) {
        cout << ">> Gagal. ID " << a.id << " sudah dipakai.\n";
        return;
    }
    a.nama = bacaTeks("Nama                : ");
    a.prodi = bacaTeks("Program studi       : ");
    a.sedangPinjam = 0;
    if (tambahAnggota(d, a))
        cout << ">> Anggota berhasil ditambahkan (isi " << d.n
             << "/" << d.kapasitas << ").\n";
    else
        cout << ">> Gagal menambahkan anggota.\n";
}

static void ubahInteraktif(DaftarAnggota& d) {
    string id = bacaKode("ID anggota yang diubah : ", "AG");
    Anggota* p = cariAnggota(d, id);
    if (p == nullptr) {
        cout << ">> Anggota " << id << " tidak ditemukan.\n";
        return;
    }
    cout << "Data saat ini:\n";
    cetakHeaderAnggota();
    cetakBarisAnggota(*p);
    cout << "Masukkan data baru:\n";
    p->nama = bacaTeks("Nama                : ");
    p->prodi = bacaTeks("Program studi       : ");
    cout << ">> Data anggota berhasil diubah.\n";
}

void menuAnggota(DaftarAnggota& d) {
    int pilihan;
    do {
        cout << "\n--- Kelola Anggota ---\n"
             << "1. Tambah anggota\n2. Ubah anggota\n"
             << "3. Tampilkan anggota\n0. Kembali\n";
        pilihan = bacaInt("Pilihan: ", 0, 3);
        switch (pilihan) {
            case 1: tambahInteraktif(d); break;
            case 2: ubahInteraktif(d); break;
            case 3: tampilAnggota(d); break;
            default: break;
        }
    } while (pilihan != 0);
}