#include <iostream>
#include <iomanip>
#include "sipus.h"


string formatRupiah(int nilai) {
    string digit = to_string(nilai);
    string hasil;
    int hitung = 0;
    for (int i = (int)digit.size() - 1; i >= 0; i--) {
        hasil.insert(hasil.begin(), digit[i]);
        hitung++;
        if (hitung % 3 == 0 && i > 0 && digit[i - 1] != '-')
            hasil.insert(hasil.begin(), '.');
    }
    return "Rp" + hasil;
}

int totalDendaRekursif(const Transaksi arr[], int n) {
    if (n <= 0) return 0;
    return arr[n - 1].denda + totalDendaRekursif(arr, n - 1);
}


int riwayatRekursif(const Transaksi arr[], int n, int idx,
                    const string& idAnggota) {
    if (idx >= n) return 0;
    int ini = 0;
    if (arr[idx].idAnggota == idAnggota) {
        const Transaksi& tr = arr[idx];
        cout << left << setw(7) << tr.nomor << setw(9) << tr.kodeBuku
             << setw(13) << formatTanggal(tr.tglPinjam)
             << setw(13) << (tr.selesai ? formatTanggal(tr.tglKembali) : "-")
             << setw(12) << (tr.selesai ? "Selesai" : "Dipinjam")
             << formatRupiah(tr.denda) << "\n";
        ini = 1;
    }
    return ini + riwayatRekursif(arr, n, idx + 1, idAnggota);
}

void menuDenda(const DaftarTransaksi& t, const DaftarAnggota& a) {
    int pilihan;
    do {
        cout << "\n--- Denda dan Riwayat ---\n"
             << "1. Total denda seluruh transaksi\n"
             << "2. Riwayat transaksi anggota\n0. Kembali\n";
        pilihan = bacaInt("Pilihan: ", 0, 2);
        if (pilihan == 1) {
            cout << ">> Total denda seluruh transaksi: "
                 << formatRupiah(totalDendaRekursif(t.data, t.n)) << "\n";
        } else if (pilihan == 2) {
            string id = bacaKode("ID anggota : ", "AG");
            const Anggota* ag = cariAnggota(a, id);
            if (ag == nullptr) {
                cout << ">> Anggota " << id << " tidak ditemukan.\n";
                continue;
            }
            cout << "Riwayat " << ag->id << " - " << ag->nama << "\n"
                 << left << setw(7) << "No" << setw(9) << "Buku"
                 << setw(13) << "Tgl pinjam" << setw(13) << "Tgl kembali"
                 << setw(12) << "Status" << "Denda\n"
                 << string(62, '-') << "\n";
            int jumlah = riwayatRekursif(t.data, t.n, 0, id);
            if (jumlah == 0)
                cout << ">> Anggota ini belum memiliki transaksi.\n";
            else
                cout << ">> " << jumlah << " transaksi.\n";
        }
    } while (pilihan != 0);
}