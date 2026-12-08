#include <iostream>
#include <sstream>
#include <cstdlib>
#include <cctype>
#include "sipus.h"

string keHurufKecil(const string& s) {
    string r = s;
    for (size_t i = 0; i < r.size(); i++)
        r[i] = (char)tolower((unsigned char)r[i]);
    return r;
}

string keHurufBesar(const string& s) {
    string r = s;
    for (size_t i = 0; i < r.size(); i++)
        r[i] = (char)toupper((unsigned char)r[i]);
    return r;
}

static string pangkas(const string& s) {
    size_t a = s.find_first_not_of(" \t\r\n");
    if (a == string::npos) return "";
    size_t b = s.find_last_not_of(" \t\r\n");
    return s.substr(a, b - a + 1);
}

static string bacaBaris(const string& prompt) {
    cout << prompt;
    string s;
    if (!getline(cin, s)) throw InputSelesai();
    return pangkas(s);
}

string bacaTeks(const string& prompt) {
    while (true) {
        string s = bacaBaris(prompt);
        if (s.empty()) {
            cout << "   Masukan tidak boleh kosong.\n";
            continue;
        }

        for (size_t i = 0; i < s.size(); i++)
            if (s[i] == '|') s[i] = '-';
        return s;
    }
}

int bacaInt(const string& prompt, int minimum, int maksimum) {
    while (true) {
        string s = bacaBaris(prompt);
        char* akhir = nullptr;
        long v = strtol(s.c_str(), &akhir, 10);
        if (!s.empty() && *akhir == '\0' && v >= minimum && v <= maksimum)
            return (int)v;
        cout << "   Masukkan angka bulat antara " << minimum
             << " dan " << maksimum << ".\n";
    }
}

string bacaKode(const string& prompt, const string& prefix) {
    while (true) {
        string s = keHurufBesar(bacaBaris(prompt));
        if (formatKodeValid(s, prefix)) return s;
        cout << "   Format harus " << prefix << "-xxx (contoh: "
             << prefix << "-001).\n";
    }
}

Tanggal bacaTanggal(const string& prompt) {
    while (true) {
        string s = bacaBaris(prompt);
        for (size_t i = 0; i < s.size(); i++)
            if (s[i] == '/' || s[i] == '-') s[i] = ' ';
        istringstream ss(s);
        Tanggal t = {0, 0, 0};
        string sisa;
        if (ss >> t.hari >> t.bulan >> t.tahun && !(ss >> sisa)
            && tanggalValid(t))
            return t;
        cout << "   Tanggal tidak valid. Format: hari bulan tahun "
                "(contoh: 3 11 2026), tahun 2000-2100.\n";
    }
}

bool bacaYaTidak(const string& prompt) {
    while (true) {
        string s = keHurufKecil(bacaBaris(prompt + " (y/n): "));
        if (s == "y" || s == "ya") return true;
        if (s == "n" || s == "t" || s == "tidak") return false;
        cout << "   Jawab dengan y atau n.\n";
    }
}