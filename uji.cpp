#include <iostream>
#include <sstream>
#include "sipus.h"
using namespace std;

int lulus = 0, gagal = 0;
streambuf* const LAYAR_ASLI = cout.rdbuf(); 

void cek(bool kondisi, const string& nama) {
    ostream layar(LAYAR_ASLI);
    layar << (kondisi ? "[LULUS] " : "[GAGAL] ") << nama << endl;
    kondisi ? lulus++ : gagal++;
}

struct TangkapKeluaran {
    ostringstream isi;
    streambuf* asli;
    TangkapKeluaran() : asli(cout.rdbuf(isi.rdbuf())) {}
    ~TangkapKeluaran() { cout.rdbuf(asli); }
    string hasil() const { return isi.str(); }
};

int main() {
    // ================= F1: kelola buku =================
    DaftarBuku d;
    inisialisasi(d, 2);
    tambahBuku(d, {"BK-002", "Struktur Data", "Wati", 0, 2024, 3, 0});
    tambahBuku(d, {"BK-001", "Algoritma", "Budi", 0, 2023, 1, 0});
    tambahBuku(d, {"BK-003", "Basis Data", "Sari", 1, 2022, 0, 0}); // memicu pembesaran
    cek(d.n == 3 && d.kapasitas >= 3, "F1 array buku membesar saat penuh");

    Buku ganda = {"BK-001", "X", "Y", 0, 2020, 1, 0};
    cek(!tambahBuku(d, ganda), "F1 kode buku ganda ditolak");

    Buku salahFormat = {"XX-001", "X", "Y", 0, 2020, 1, 0};
    cek(!tambahBuku(d, salahFormat), "F1 format kode salah ditolak (batas)");

    Buku salahKategori = {"BK-009", "X", "Y", JML_KATEGORI, 2020, 1, 0};
    cek(!tambahBuku(d, salahKategori), "F1 kategori di luar rentang ditolak (batas)");

    tambahBuku(d, {"BK-004", "Jaringan", "Rina", 2, 2021, 5, 0});
    cek(hapusBuku(d, "BK-004") && d.n == 3 && cariKode(d, "BK-004") == nullptr,
        "F1 hapus buku yang ada");
    cek(!hapusBuku(d, "BK-999"), "F1 hapus kode yang tidak ada gagal (batas)");

    // ================= F2: kelola anggota =================
    DaftarAnggota a;
    inisialisasi(a, 2);
    tambahAnggota(a, {"AG-001", "Andi", "Informatika", 0});
    tambahAnggota(a, {"AG-002", "Bella", "Sistem Informasi", 0});
    tambahAnggota(a, {"AG-003", "Candra", "Informatika", 0}); // memicu pembesaran
    cek(a.n == 3 && a.kapasitas >= 3, "F2 array anggota membesar saat penuh");
    cek(!tambahAnggota(a, {"AG-001", "Dobel", "TI", 0}), "F2 ID anggota ganda ditolak");
    cek(cariAnggota(a, "AG-002") != nullptr && cariAnggota(a, "AG-099") == nullptr,
        "F2 cari anggota ada dan tidak ada");

    // ================= F3: peminjaman =================
    DaftarTransaksi t;
    inisialisasi(t, 2);
    Tanggal tgl = {3, 11, 2026};

    {
        TangkapKeluaran diam;
        // Stok awal: BK-002=3, BK-001=1, BK-003=0
        bool ok = pinjamBuku(t, d, a, "AG-001", "BK-001", tgl);
        cek(ok && t.n == 1 && cariKode(d, "BK-001")->stok == 0
                && cariAnggota(a, "AG-001")->sedangPinjam == 1
                && cariKode(d, "BK-001")->totalDipinjam == 1,
            "F3 pinjam sukses mengubah stok, anggota, dan transaksi");

        cek(!pinjamBuku(t, d, a, "AG-002", "BK-001", tgl) && t.n == 1,
            "F3 pinjam buku stok 0 ditolak (batas)");
        cek(!pinjamBuku(t, d, a, "AG-002", "BK-003", tgl),
            "F3 pinjam buku dengan stok awal 0 ditolak (batas)");
        cek(!pinjamBuku(t, d, a, "AG-099", "BK-002", tgl),
            "F3 anggota tidak ada ditolak");
        cek(!pinjamBuku(t, d, a, "AG-002", "BK-099", tgl),
            "F3 buku tidak ada ditolak");

        // AG-001 sudah 1 buku; tambah buku agar bisa menguji batas 3
        tambahBuku(d, {"BK-005", "Kalkulus", "Joko", 3, 2020, 5, 0});
        tambahBuku(d, {"BK-006", "Jaringan", "Rina", 2, 2021, 5, 0});
        bool b2 = pinjamBuku(t, d, a, "AG-001", "BK-002", tgl);
        bool b3 = pinjamBuku(t, d, a, "AG-001", "BK-005", tgl);
        bool b4 = pinjamBuku(t, d, a, "AG-001", "BK-006", tgl);
        cek(b2 && b3 && !b4 && cariAnggota(a, "AG-001")->sedangPinjam == MAKS_PINJAM,
            "F3 meminjam buku ke-4 ditolak (batas)");
    }
    cek(bukuSedangDipinjam(t, "BK-001") && !bukuSedangDipinjam(t, "BK-006"),
        "F3 status buku sedang dipinjam (mencegah penghapusan)");

    // ================= F4: pengembalian =================
    cek(selisihHari({28, 2, 2024}, {1, 3, 2024}) == 2,
        "F4 selisih hari melewati 29 Februari (tahun kabisat)");
    cek(selisihHari({31, 12, 2025}, {1, 1, 2026}) == 1,
        "F4 selisih hari melewati pergantian tahun");
    Tanggal batas = tambahHari({3, 11, 2026}, LAMA_PINJAM);
    cek(batas.hari == 10 && batas.bulan == 11 && batas.tahun == 2026,
        "F4 tambah 7 hari dari 3/11/2026 = 10/11/2026");

    int hari = -1, denda = -1;
    hitungKeterlambatan({3, 11, 2026}, {10, 11, 2026}, hari, denda);
    cek(hari == 0 && denda == 0, "F4 kembali tepat hari ke-7 tanpa denda (batas)");
    hitungKeterlambatan({3, 11, 2026}, {11, 11, 2026}, hari, denda);
    cek(hari == 1 && denda == DENDA_HARIAN, "F4 terlambat 1 hari didenda Rp1.000 (batas)");
    hitungKeterlambatan({3, 11, 2026}, {20, 11, 2026}, hari, denda);
    cek(hari == 10 && denda == 10000, "F4 terlambat 10 hari didenda Rp10.000");

    {
        TangkapKeluaran diam;
        // Transaksi 1 (BK-001, AG-001): kembali terlambat 10 hari
        bool k1 = kembalikanBuku(t, d, a, 1, {20, 11, 2026});
        cek(k1 && t.data[0].selesai && t.data[0].denda == 10000
                && cariKode(d, "BK-001")->stok == 1
                && cariAnggota(a, "AG-001")->sedangPinjam == 2,
            "F4 kembali terlambat: denda, stok, dan pinjaman anggota diperbarui");

        // Transaksi 2 (BK-002): kembali tepat waktu
        bool k2 = kembalikanBuku(t, d, a, 2, {10, 11, 2026});
        cek(k2 && t.data[1].denda == 0, "F4 kembali tepat waktu tanpa denda");

        cek(!kembalikanBuku(t, d, a, 1, {21, 11, 2026}),
            "F4 pengembalian ganda ditolak (batas)");
        cek(!kembalikanBuku(t, d, a, 99, {21, 11, 2026}),
            "F4 nomor transaksi tidak ada ditolak");
        cek(!kembalikanBuku(t, d, a, 3, {1, 11, 2026}),
            "F4 tanggal kembali sebelum tanggal pinjam ditolak (batas)");
        cek(!kembalikanBuku(t, d, a, 3, {31, 2, 2026}),
            "F4 tanggal tidak valid ditolak (batas)");
    }

    // ================= F5: pencarian =================
    cek(cariKode(d, "BK-005") != nullptr && cariKode(d, "BK-999") == nullptr,
        "F5 cari kode: ada mengembalikan pointer, tidak ada nullptr");

    {
        TangkapKeluaran tangkap;
        cariJudul(d, "STRUKTUR");
        string keluaran = tangkap.hasil();
        cek(keluaran.find("BK-002") != string::npos
                && keluaran.find("BK-001") == string::npos,
            "F5 cari judul tidak peka huruf besar/kecil");
    }
    {
        TangkapKeluaran tangkap;
        cariJudul(d, "tidak-ada-judul-ini");
        cek(tangkap.hasil().find("Tidak ada") != string::npos,
            "F5 cari judul yang tidak ada (batas)");
    }

    // ================= F6: pengurutan =================
    {
        DaftarBuku s1 = salin(d), s2 = salin(d);
        long c1 = urutkanSederhana(s1, URUT_JUDUL);
        long c2 = urutkanMerge(s2, URUT_JUDUL);
        bool urut = true, sama = (s1.n == s2.n);
        for (int i = 1; i < s1.n; i++)
            if (keHurufKecil(s1.data[i - 1].judul) > keHurufKecil(s1.data[i].judul))
                urut = false;
        for (int i = 0; sama && i < s1.n; i++)
            if (s1.data[i].kode != s2.data[i].kode) sama = false;
        cek(urut && sama && c1 > 0 && c2 > 0,
            "F6 selection sort dan merge sort menghasilkan urutan judul yang sama");
        bebaskan(s1);
        bebaskan(s2);
    }
    {
        DaftarBuku s = salin(d);
        urutkanMerge(s, URUT_DIPINJAM);
        bool turun = true;
        for (int i = 1; i < s.n; i++)
            if (s.data[i - 1].totalDipinjam < s.data[i].totalDipinjam) turun = false;
        cek(turun, "F6 urut berdasarkan jumlah dipinjam (terbanyak dulu)");
        bebaskan(s);
    }
    {
        DaftarBuku kosong;
        inisialisasi(kosong, 1);
        cek(urutkanSederhana(kosong, URUT_KODE) == 0
                && urutkanMerge(kosong, URUT_KODE) == 0,
            "F6 mengurutkan data kosong aman (batas)");
        bebaskan(kosong);
    }

    urutkanKode(d); // urutan kode: BK-001, 002, 003, 005, 006
    cek(d.data[0].kode == "BK-001" && d.data[0].penulis == "Budi"
            && d.data[1].kode == "BK-002" && d.data[1].penulis == "Wati",
        "F6 record ditukar utuh (penulis ikut berpindah)");

    // F5 lanjutan: binary search rekursif pada data terurut
    int pos = binarySearchKode(d.data, 0, d.n - 1, "BK-003");
    cek(pos == 2, "F5 binary search rekursif menemukan BK-003");
    cek(binarySearchKode(d.data, 0, d.n - 1, "BK-001") == 0
            && binarySearchKode(d.data, 0, d.n - 1, "BK-006") == d.n - 1,
        "F5 binary search elemen pertama dan terakhir (batas)");
    cek(binarySearchKode(d.data, 0, d.n - 1, "BK-777") == -1,
        "F5 binary search kode tidak ada mengembalikan -1 (batas)");
    Buku hasil;
    cek(cariKodeBiner(d, "BK-005", hasil) && hasil.judul == "Kalkulus"
            && !cariKodeBiner(d, "BK-555", hasil),
        "F5 cariKodeBiner (salinan terurut) ada dan tidak ada");

    // ================= F7: laporan rekap =================
    {
        // Tambah dua transaksi pada bulan lain agar rekap bervariasi
        TangkapKeluaran diam;
        pinjamBuku(t, d, a, "AG-002", "BK-006", {5, 1, 2026});  // kategori 2, Jan
        pinjamBuku(t, d, a, "AG-003", "BK-005", {9, 12, 2026}); // kategori 3, Des
    }
    int rekap[JML_KATEGORI][JML_BULAN];
    isiRekap(t, d, rekap, 2026);
    int total = 0;
    for (int i = 0; i < JML_KATEGORI; i++)
        for (int j = 0; j < JML_BULAN; j++) total += rekap[i][j];
    cek(total == t.n && rekap[2][0] == 1 && rekap[3][11] == 1,
        "F7 rekap kategori x bulan menghitung semua transaksi");

    isiRekap(t, d, rekap, 2030);
    total = 0;
    for (int i = 0; i < JML_KATEGORI; i++)
        for (int j = 0; j < JML_BULAN; j++) total += rekap[i][j];
    cek(total == 0, "F7 rekap tahun tanpa data bernilai nol (batas)");

    isiRekap(t, d, rekap, 2026);
    {
        TangkapKeluaran tangkap;
        tampilRekap(rekap, NAMA_KATEGORI);
        string keluaran = tangkap.hasil();
        cek(keluaran.find("Total") != string::npos
                && keluaran.find("Kategori terpopuler") != string::npos,
            "F7 tampilan rekap memuat total dan kategori terpopuler");
    }

    // ================= F8: denda dan riwayat (rekursif) =================
    cek(totalDendaRekursif(t.data, t.n) == 10000,
        "F8 total denda rekursif seluruh transaksi");
    cek(totalDendaRekursif(t.data, 0) == 0, "F8 total denda data kosong (basis rekursi)");
    {
        TangkapKeluaran diam;
        int jumlah = riwayatRekursif(t.data, t.n, 0, "AG-001");
        cek(jumlah == 3, "F8 riwayat rekursif anggota AG-001 = 3 transaksi");
        cek(riwayatRekursif(t.data, t.n, 0, "AG-404") == 0,
            "F8 riwayat anggota tanpa transaksi (batas)");
    }
    cek(formatRupiah(0) == "Rp0" && formatRupiah(1000) == "Rp1.000"
            && formatRupiah(1234567) == "Rp1.234.567",
        "F8 format rupiah dengan pemisah ribuan");

    // ================= Memori dinamis =================
    bebaskan(d);
    bebaskan(a);
    bebaskan(t);
    cek(d.data == nullptr && a.data == nullptr && t.data == nullptr,
        "memori dibebaskan (ketiga array dinamis)");

    cout << lulus << " lulus, " << gagal << " gagal\n";
    return gagal == 0 ? 0 : 1;
}
