#include <iostream>
#include "sipus.h"
using namespace std;

static void tampilMenu() {
    cout << "\n===== SiPus: Perpustakaan Mini =====\n"
         << " 1. Kelola Buku        6. Cari Buku\n"
         << " 2. Kelola Anggota     7. Laporan Bulanan\n"
         << " 3. Daftar Buku        8. Denda dan Riwayat\n"
         << " 4. Pinjam Buku        9. Urutkan Buku\n"
         << " 5. Kembalikan Buku   10. Simpan Data\n"
         << " 0. Keluar\n";
}

int main() {
    DaftarBuku buku;
    DaftarAnggota anggota;
    DaftarTransaksi transaksi;
    inisialisasi(buku, 4); 
    inisialisasi(anggota, 4);
    inisialisasi(transaksi, 4);

    try {
        muatSemua(buku, anggota, transaksi);

        int pilihan;
        do {
            tampilMenu();
            pilihan = bacaInt("Pilihan: ", 0, 10);
            switch (pilihan) {
                case 1: menuBuku(buku, transaksi); break;
                case 2: menuAnggota(anggota); break;
                case 3: tampilBuku(buku); break;
                case 4: menuPinjam(transaksi, buku, anggota); break;
                case 5: menuKembali(transaksi, buku, anggota); break;
                case 6: menuCari(buku); break;
                case 7: menuLaporan(transaksi, buku); break;
                case 8: menuDenda(transaksi, anggota); break;
                case 9: menuUrut(buku); break;
                case 10:
                    if (simpanSemua(buku, anggota, transaksi))
                        cout << ">> Data berhasil disimpan.\n";
                    else
                        cout << ">> Gagal menyimpan data.\n";
                    break;
                default: break;
            }
        } while (pilihan != 0);
    } catch (const InputSelesai&) {
        cout << "\n>> Masukan berakhir, program ditutup.\n";
    }

    if (simpanSemua(buku, anggota, transaksi))
        cout << ">> Data tersimpan. Sampai jumpa!\n";
    else
        cout << ">> Peringatan: data gagal disimpan.\n";

    bebaskan(buku); 
    bebaskan(anggota);
    bebaskan(transaksi);
    return 0;
}
