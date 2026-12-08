#ifndef SIPUS_H
#define SIPUS_H

#include <string>
using namespace std;

const int JML_KATEGORI = 5;  
const int JML_BULAN = 12;    
const int MAKS_PINJAM = 3;    
const int DENDA_HARIAN = 1000;
const int LAMA_PINJAM = 7;


const int URUT_KODE = 1;
const int URUT_JUDUL = 2;
const int URUT_DIPINJAM = 3;

struct Tanggal {
    int hari, bulan, tahun;
};

struct Buku {
    string kode;     
    string judul;
    string penulis;
    int kategori;    
    int tahun;
    int stok;       
    int totalDipinjam; 
};

struct Anggota {
    string id;       
    string nama;
    string prodi;
    int sedangPinjam; 
};

struct Transaksi {
    int nomor;
    string idAnggota;
    string kodeBuku;
    Tanggal tglPinjam;
    Tanggal tglKembali; 
    bool selesai;
    int denda;
    int kategori;    
};

struct DaftarBuku {
    Buku* data; int n, kapasitas;
};
struct DaftarAnggota {
    Anggota* data; int n, kapasitas;
};
struct DaftarTransaksi {
    Transaksi* data; int n, kapasitas;
};


struct InputSelesai {};

extern const string NAMA_KATEGORI[JML_KATEGORI];


string keHurufKecil(const string& s);
string keHurufBesar(const string& s);
string bacaTeks(const string& prompt);
int bacaInt(const string& prompt, int minimum, int maksimum);
string bacaKode(const string& prompt, const string& prefix);
Tanggal bacaTanggal(const string& prompt);
bool bacaYaTidak(const string& prompt);


bool formatKodeValid(const string& s, const string& prefix);
void inisialisasi(DaftarBuku& d, int kapasitasAwal);
void bebaskan(DaftarBuku& d);
bool tambahBuku(DaftarBuku& d, const Buku& b);
bool hapusBuku(DaftarBuku& d, const string& kode);
DaftarBuku salin(const DaftarBuku& d);
void cetakHeaderBuku();
void cetakBarisBuku(const Buku& b);
void tampilBuku(const DaftarBuku& d);
void menuBuku(DaftarBuku& d, const DaftarTransaksi& t);


void inisialisasi(DaftarAnggota& d, int kapasitasAwal);
void bebaskan(DaftarAnggota& d);
bool tambahAnggota(DaftarAnggota& d, const Anggota& a);
Anggota* cariAnggota(DaftarAnggota& d, const string& id);
const Anggota* cariAnggota(const DaftarAnggota& d, const string& id);
void tampilAnggota(const DaftarAnggota& d);
void menuAnggota(DaftarAnggota& d);

// ---- Peminjaman (F3) : peminjaman.cpp ----
void inisialisasi(DaftarTransaksi& d, int kapasitasAwal);
void bebaskan(DaftarTransaksi& d);
void tambahTransaksi(DaftarTransaksi& d, const Transaksi& tr);
bool pinjamBuku(DaftarTransaksi& t, DaftarBuku& b,
                DaftarAnggota& a, const string& idAg,
                const string& kodeBk, const Tanggal& tgl);
bool bukuSedangDipinjam(const DaftarTransaksi& t, const string& kode);
void menuPinjam(DaftarTransaksi& t, DaftarBuku& b, DaftarAnggota& a);


bool tanggalValid(const Tanggal& t);
int selisihHari(const Tanggal& awal, const Tanggal& akhir);
Tanggal tambahHari(const Tanggal& t, int jumlah);
string formatTanggal(const Tanggal& t);
void hitungKeterlambatan(const Tanggal& pinjam, const Tanggal& kembali,
                         int& hariTerlambat, int& denda);
bool kembalikanBuku(DaftarTransaksi& t, DaftarBuku& b,
                    DaftarAnggota& a, int nomor,
                    const Tanggal& tgl);
void tampilTransaksiAktif(const DaftarTransaksi& t);
void menuKembali(DaftarTransaksi& t, DaftarBuku& b, DaftarAnggota& a);


Buku* cariKode(DaftarBuku& d, const string& kode);
int binarySearchKode(const Buku arr[], int kiri,
                     int kanan, const string& kode);
bool cariKodeBiner(const DaftarBuku& d, const string& kode, Buku& hasil);
void cariJudul(const DaftarBuku& d, const string& kata);
void menuCari(const DaftarBuku& d);


long urutkanSederhana(DaftarBuku& d, int kriteria); 
long urutkanMerge(DaftarBuku& d, int kriteria);     
void urutkanKode(DaftarBuku& d);
void menuUrut(DaftarBuku& d);


void isiRekap(const DaftarTransaksi& t, const DaftarBuku& b,
              int rekap[][JML_BULAN], int tahun = 0);
void tampilRekap(const int rekap[][JML_BULAN],
                 const string namaKategori[]);
void menuLaporan(const DaftarTransaksi& t, const DaftarBuku& b);


string formatRupiah(int nilai);
int totalDendaRekursif(const Transaksi arr[], int n);
int riwayatRekursif(const Transaksi arr[], int n, int idx,
                    const string& idAnggota);
void menuDenda(const DaftarTransaksi& t, const DaftarAnggota& a);


bool simpanSemua(const DaftarBuku& b, const DaftarAnggota& a,
                 const DaftarTransaksi& t);
bool muatSemua(DaftarBuku& b, DaftarAnggota& a, DaftarTransaksi& t);

#endif