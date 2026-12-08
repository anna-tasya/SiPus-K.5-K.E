#include <iostream>
#include <iomanip>
#include <sstream>
#include "sipus.h"

static int hariDalamBulan(int bulan, int tahun) {
    static const int hb[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    bool kabisat = (tahun % 4 == 0 && tahun % 100 != 0) || tahun % 400 == 0;
    if (bulan == 2 && kabisat) return 29;
    return hb[bulan - 1];
}

bool tanggalValid(const Tanggal& t) {
    if (t.tahun < 2000 || t.tahun > 2100) return false;
    if (t.bulan < 1 || t.bulan > 12) return false;
    return t.hari >= 1 && t.hari <= hariDalamBulan(t.bulan, t.tahun);
}

static long hariAbsolut(const Tanggal& t) {
    long y = t.tahun, m = t.bulan, d = t.hari;
    if (m <= 2) y--;
    long era = (y >= 0 ? y : y - 399) / 400;
    long yoe = y - era * 400;
    long doy = (153 * (m + (m > 2 ? -3 : 9)) + 2) / 5 + d - 1;
    long doe = yoe * 365 + yoe / 4 - yoe / 100 + doy;
    return era * 146097 + doe - 719468;
}

static Tanggal dariHariAbsolut(long z) {
    z += 719468;
    long era = (z >= 0 ? z : z - 146096) / 146097;
    long doe = z - era * 146097;
    long yoe = (doe - doe / 1460 + doe / 36524 - doe / 146096) / 365;
    long y = yoe + era * 400;
    long doy = doe - (365 * yoe + yoe / 4 - yoe / 100);
    long mp = (5 * doy + 2) / 153;
    long d = doy - (153 * mp + 2) / 5 + 1;
    long m = mp < 10 ? mp + 3 : mp - 9;
    if (m <= 2) y++;
    Tanggal t = {(int)d, (int)m, (int)y};
    return t;
}

int selisihHari(const Tanggal& awal, const Tanggal& akhir) {
    return (int)(hariAbsolut(akhir) - hariAbsolut(awal));
}

Tanggal tambahHari(const Tanggal& t, int jumlah) {
    return dariHariAbsolut(hariAbsolut(t) + jumlah);
}

string formatTanggal(const Tanggal& t) {
    ostringstream os;
    os << setfill('0') << setw(2) << t.hari << "/" << setw(2) << t.bulan
       << "/" << setw(4) << t.tahun;
    return os.str();
}

void hitungKeterlambatan(const Tanggal& pinjam, const Tanggal& kembali,
                         int& hariTerlambat, int& denda) {
    int lama = selisihHari(pinjam, kembali);
    hariTerlambat = lama > LAMA_PINJAM ? lama - LAMA_PINJAM : 0;
    denda = hariTerlambat * DENDA_HARIAN;
}

bool kembalikanBuku(DaftarTransaksi& t, DaftarBuku& b,
                    DaftarAnggota& a, int nomor,
                    const Tanggal& tgl) {
    if (!tanggalValid(tgl)) {
        cout << ">> Gagal. Tanggal tidak valid.\n";
        return false;
    }
    Transaksi* tr = nullptr;
    for (int i = 0; i < t.n; i++)
        if (t.data[i].nomor == nomor) { tr = &t.data[i]; break; }
    if (tr == nullptr) {
        cout << ">> Gagal. Transaksi nomor " << nomor << " tidak ditemukan.\n";
        return false;
    }
    if (tr->selesai) {
        cout << ">> Gagal. Transaksi nomor " << nomor
             << " sudah dikembalikan.\n";
        return false;
    }
    if (selisihHari(tr->tglPinjam, tgl) < 0) {
        cout << ">> Gagal. Tanggal kembali lebih awal dari tanggal pinjam ("
             << formatTanggal(tr->tglPinjam) << ").\n";
        return false;
    }

    int terlambat, denda;
    hitungKeterlambatan(tr->tglPinjam, tgl, terlambat, denda);
    tr->tglKembali = tgl;
    tr->selesai = true;
    tr->denda = denda;

    Buku* bk = cariKode(b, tr->kodeBuku);
    if (bk != nullptr) bk->stok++;
    Anggota* ag = cariAnggota(a, tr->idAnggota);
    if (ag != nullptr && ag->sedangPinjam > 0) ag->sedangPinjam--;

    cout << ">> Buku " << tr->kodeBuku << " dikembalikan oleh "
         << tr->idAnggota << ".\n";
    if (terlambat > 0)
        cout << ">> Terlambat " << terlambat << " hari. Denda: "
             << formatRupiah(denda) << "\n";
    else
        cout << ">> Tepat waktu. Tidak ada denda.\n";
    return true;
}

void tampilTransaksiAktif(const DaftarTransaksi& t) {
    bool ada = false;
    for (int i = 0; i < t.n; i++) {
        const Transaksi& tr = t.data[i];
        if (tr.selesai) continue;
        if (!ada) {
            cout << left << setw(7) << "No" << setw(9) << "Anggota"
                 << setw(9) << "Buku" << setw(13) << "Tgl pinjam"
                 << "Batas kembali\n" << string(50, '-') << "\n";
            ada = true;
        }
        cout << left << setw(7) << tr.nomor << setw(9) << tr.idAnggota
             << setw(9) << tr.kodeBuku << setw(13) << formatTanggal(tr.tglPinjam)
             << formatTanggal(tambahHari(tr.tglPinjam, LAMA_PINJAM)) << "\n";
    }
    if (!ada) cout << ">> Tidak ada buku yang sedang dipinjam.\n";
}

void menuKembali(DaftarTransaksi& t, DaftarBuku& b, DaftarAnggota& a) {
    cout << "\n--- Kembalikan Buku ---\n";
    tampilTransaksiAktif(t);
    bool adaAktif = false;
    for (int i = 0; i < t.n; i++)
        if (!t.data[i].selesai) { adaAktif = true; break; }
    if (!adaAktif) return;
    int nomor = bacaInt("Nomor transaksi : ", 1, 1000000);
    Tanggal tgl = bacaTanggal("Tanggal kembali (hari bulan tahun) : ");
    kembalikanBuku(t, b, a, nomor, tgl);
}