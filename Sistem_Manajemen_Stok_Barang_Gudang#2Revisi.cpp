#include <iostream>
#include <fstream>   // Diperlukan untuk baca/tulis file (ifstream & ofstream)
#include <cstdlib>   // Diperlukan untuk system("cls") / system("clear")
#include <cstdio>    // Diperlukan untuk EOF
#include <string>    // Diperlukan untuk string
#include <sstream>   // Diperlukan untuk stringstream

using namespace std;

// ---- Deklarasi Global/Keseluruhan & Array ----
// (VOID = Kosong / tidak ada)
const int MAX_BARANG = 500; // Kapasitas Maksimum Gudang [Kelompok 3]
const string NAMA_FILE_EXCEL = "stok_barang_gudang.csv"; // Bisa dibuka langsung di Excel

string idBarang[MAX_BARANG];
string namaBarang[MAX_BARANG];
int stokBarang[MAX_BARANG];
int hargaBarang[MAX_BARANG];
int jumlahData = 0; // Menghitung Jumlah Barang Saat Ini

// ---- Kode Warna Terminal ANSI (Bisa jalan di banyak compiler & terminal) ----
const int WARNA_DEFAULT = 0;  // Reset warna
const int WARNA_BIRU    = 34; // Biru
const int WARNA_HIJAU   = 32; // Hijau (sukses / aman)
const int WARNA_CYAN    = 36; // Cyan (garis / bingkai / label input)
const int WARNA_MERAH   = 31; // Merah (peringatan / error / habis)
const int WARNA_UNGU    = 35; // Ungu/Magenta (ringkasan)
const int WARNA_KUNING  = 33; // Kuning (nomor menu / header / menipis)
const int WARNA_PUTIH   = 37; // Putih (judul / teks utama)

// --- Prototipe Fungsi Bantu (Mudah Dipahami) ---
void warna(int kode);
void resetWarna();
void bersihkanLayar();
void muatDataExcel();
void simpanDataExcel();

// --- Prototipe Fungsi (Kerangka Modul FINAL Project) ---
void tampilkanData(); // Akbar
void tambahBarang();  // Rauf
void ubahStok();      // Dimas
void hapusBarang();   // Lidiya
void cariBarang();    // Amir

int main() {
    // Saat program mulai, coba muat data yang pernah disimpan ke file CSV/Excel
    muatDataExcel();

    int pilihan;
    // Kita pakai Perulangan do-while: Menu-nya akan terus berulang hingga user memilih keluar
    do {
        bersihkanLayar(); // Digunakan untuk membersihkan layar terminal setiap balik ke menu
        warna(WARNA_CYAN);
        cout << "======================================================================" << endl;
        warna(WARNA_PUTIH);
        cout << "                 SISTEM MANAJEMEN STOK BARANG GUDANG                  " << endl;
        warna(WARNA_KUNING);
        cout << "                     FINAL PROJECT - KELOMPOK 3                       " << endl;
        warna(WARNA_CYAN);
        cout << "======================================================================" << endl;
        resetWarna();

        warna(WARNA_KUNING); cout << "  1. "; warna(WARNA_PUTIH); cout << "Lihat Daftar Barang" << endl;
        warna(WARNA_KUNING); cout << "  2. "; warna(WARNA_PUTIH); cout << "Tambah Barang Baru" << endl;
        warna(WARNA_KUNING); cout << "  3. "; warna(WARNA_PUTIH); cout << "Ubah / Update Stok Barang" << endl;
        warna(WARNA_KUNING); cout << "  4. "; warna(WARNA_PUTIH); cout << "Hapus Barang Gudang" << endl;
        warna(WARNA_KUNING); cout << "  5. "; warna(WARNA_PUTIH); cout << "Cari Barang Gudang" << endl;
        warna(WARNA_MERAH);  cout << "  6. "; warna(WARNA_PUTIH); cout << "Keluar Program" << endl;

        warna(WARNA_CYAN);
        cout << "----------------------------------------------------------------------" << endl;
        cout << "Pilih menu [1-6]: ";
        resetWarna();
        cin >> pilihan;

        // Jika user mengetik huruf di menu utama, bersihkan error cin
        if (cin.fail()) {
            cin.clear();
            while (cin.peek() != '\n' && cin.peek() != EOF) cin.get();
            pilihan = 0;
        }

        // Ini percabangan switch-case untuk mengarahkan pilihan user
        switch (pilihan) {
            case 1:
                tampilkanData();
                break;
            case 2:
                tambahBarang();
                break;
            case 3:
                ubahStok();
                break;
            case 4:
                hapusBarang();
                break;
            case 5:
                cariBarang();
                break;
            case 6:
                simpanDataExcel(); // Pastikan data terakhir tersimpan sebelum keluar
                warna(WARNA_HIJAU);
                cout << "\nTerima kasih telah menggunakan program ini!" << endl;
                cout << "Data tersimpan di file: " << NAMA_FILE_EXCEL << endl;
                resetWarna();
                break;
            default:
                warna(WARNA_MERAH);
                cout << "\nPilihan tidak valid! Silahkan coba lagi." << endl;
                resetWarna();
                break;
        }

        // Ini adalah Jeda agar user bisa membaca pesan sebelum layar dibersihkan lagi
        if (pilihan != 6) {
            warna(WARNA_KUNING);
            cout << "\nTekan Enter untuk kembali ke Menu....";
            resetWarna();
            cin.ignore(10000, '\n'); // membersihkan sisa Enter dari input sebelumnya
            cin.get();                // menahan program sampai user menekan Enter
        }

    } while (pilihan != 6);

    return 0;
}

// ---- Implementasi Fungsi Bantu Sederhana ----

void warna(int kode) {
    if (kode == WARNA_DEFAULT) {
        cout << "\033[0m";
    } else {
        cout << "\033[1;" << (kode + 60) << "m";
    }
}

void resetWarna() {
    cout << "\033[0m";
}

void bersihkanLayar() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

// Simpan seluruh data array ke file CSV agar bisa dibuka di Microsoft Excel
void simpanDataExcel() {
    ofstream file(NAMA_FILE_EXCEL.c_str());
    if (!file.is_open()) {
        warna(WARNA_MERAH);
        cout << "[!] Gagal menyimpan file " << NAMA_FILE_EXCEL
             << " (pastikan file tidak sedang dibuka di Excel)." << endl;
        resetWarna();
        return;
    }

    // Header kolom untuk Excel
    file << "ID Barang,Nama Barang,Stok,Harga" << endl;

    for (int i = 0; i < jumlahData; i++) {
        file << idBarang[i] << ","
             << namaBarang[i] << ","
             << stokBarang[i] << ","
             << hargaBarang[i] << endl;
    }

    file.close();
}

// Muat data dari file CSV jika file sudah ada
void muatDataExcel() {
    ifstream file(NAMA_FILE_EXCEL.c_str());
    if (!file.is_open()) {
        return; // File belum ada, biarkan kosong dulu (akan terisi data awal saat lihat data)
    }

    string baris;
    jumlahData = 0;
    bool barisPertama = true;

    while (getline(file, baris)) {
        if (baris.empty()) continue;

        // Buang karakter '\r' jika file dibuat/diedit di Windows
        if (!baris.empty() && baris[baris.size() - 1] == '\r') {
            baris.erase(baris.size() - 1);
        }

        // Lewati baris header kolom
        if (barisPertama) {
            barisPertama = false;
            if (baris.find("ID Barang") == 0) {
                continue;
            }
        }

        if (jumlahData >= MAX_BARANG) break;

        stringstream ss(baris);
        string id, nama, stokStr, hargaStr;

        if (getline(ss, id, ',') &&
            getline(ss, nama, ',') &&
            getline(ss, stokStr, ',') &&
            getline(ss, hargaStr)) {
            if (!id.empty() && !nama.empty()) {
                idBarang[jumlahData]    = id;
                namaBarang[jumlahData]  = nama;
                stokBarang[jumlahData]  = atoi(stokStr.c_str());
                hargaBarang[jumlahData] = atoi(hargaStr.c_str());
                jumlahData++;
            }
        }
    }

    file.close();
}

// ---- Implementasi Fungsi Utama (VOID) ----

void tampilkanData() {
    bersihkanLayar();
    warna(WARNA_CYAN);
    cout << "======================================================================" << endl;
    warna(WARNA_PUTIH);
    cout << "                     DAFTAR STOK BARANG GUDANG                        " << endl;
    warna(WARNA_CYAN);
    cout << "======================================================================" << endl;
    resetWarna();
    // fungsi ini diisi oleh Akbar

    // Inisialisasi data awal jika file CSV belum ada & data masih kosong
    static bool sudahDiisi = false;
    if (!sudahDiisi && jumlahData == 0) {
        string initID[]   = {"BRG001", "BRG002", "BRG003", "BRG004", "BRG005"};
        string initNama[] = {"Beras", "Gula", "Teh", "Kopi", "Telur"};
        int initStok[]    = {20, 20, 20, 20, 20};
        int initHarga[]   = {15000, 17500, 8000, 12000, 28000};

        for (int i = 0; i < 5; i++) {
            idBarang[i]    = initID[i];
            namaBarang[i]  = initNama[i];
            stokBarang[i]  = initStok[i];
            hargaBarang[i] = initHarga[i];
        }
        jumlahData = 5;
        sudahDiisi = true;
        simpanDataExcel();
    }

    // 1. Cek apakah data masih kosong
    if (jumlahData == 0) {
        warna(WARNA_MERAH);
        cout << "Data barang masih kosong! Silakan tambah barang terlebih dahulu." << endl;
        resetWarna();
        return;
    }

    // 2. Header Tabel
    warna(WARNA_KUNING);
    cout << "No.  | ID Barang   | Nama Barang              | Stok    | Harga" << endl;
    warna(WARNA_CYAN);
    cout << "----------------------------------------------------------------------" << endl;
    resetWarna();

    int totalStok = 0;

    // 3. Menampilkan seluruh data dari array paralel
    for (int i = 0; i < jumlahData; i++) {
        stringstream ssNo; // ubah angka jadi teks
        ssNo << (i + 1) << ".";
        string noStr = ssNo.str();
        while (noStr.length() < 4) noStr += " ";

        string idStr = idBarang[i];
        while (idStr.length() < 11) idStr += " ";

        string namaStr = namaBarang[i];
        if (namaStr.length() > 24) {
            namaStr = namaStr.substr(0, 21) + "...";
        }
        while (namaStr.length() < 24) namaStr += " ";

        stringstream ssStok;
        ssStok << stokBarang[i];
        string stokStr = ssStok.str();
        while (stokStr.length() < 7) stokStr += " ";

        warna(WARNA_KUNING);
        cout << noStr;
        warna(WARNA_CYAN);
        cout << " | " << idStr << " | ";
        warna(WARNA_PUTIH);
        cout << namaStr << " | ";

        // Warna stok otomatis sesuai jumlahnya
        if (stokBarang[i] == 0) {
            warna(WARNA_MERAH);
        } else if (stokBarang[i] <= 5) {
            warna(WARNA_KUNING);
        } else {
            warna(WARNA_HIJAU);
        }
        cout << stokStr;

        resetWarna();
        cout << " | ";
        warna(WARNA_HIJAU);
        cout << "Rp " << hargaBarang[i] << endl;
        resetWarna();

        totalStok += stokBarang[i];
    }

    // 4. Ringkasan Total
    warna(WARNA_CYAN);
    cout << "----------------------------------------------------------------------" << endl;
    warna(WARNA_UNGU);
    cout << "Total Jenis Barang : " << jumlahData << " jenis" << endl;
    cout << "Total Seluruh Stok : " << totalStok << " unit" << endl;
    warna(WARNA_CYAN);
    cout << "======================================================================" << endl;
    resetWarna();
}

void tambahBarang() {
    bersihkanLayar();
    warna(WARNA_CYAN);
    cout << "======================================================================" << endl;
    warna(WARNA_PUTIH);
    cout << "                          TAMBAH BARANG BARU                          " << endl;
    warna(WARNA_CYAN);
    cout << "======================================================================" << endl;
    resetWarna();
    // fungsi ini diisi oleh Rauf

    // 1. Cek apakah gudang sudah penuh
    if (jumlahData >= MAX_BARANG) {
        warna(WARNA_MERAH);
        cout << "Gudang penuh! Kapasitas maksimal " << MAX_BARANG << " jenis barang." << endl;
        resetWarna();
        return;
    }

    // 2. Input ID Barang (tidak boleh kembar)
    string idBaru;
    warna(WARNA_CYAN);
    cout << "Masukkan ID Barang (contoh: BRG006): ";
    resetWarna();
    cin >> idBaru;

    for (int i = 0; i < jumlahData; i++) {
        if (idBarang[i] == idBaru) {
            warna(WARNA_MERAH);
            cout << "ID " << idBaru << " sudah dipakai oleh \"" << namaBarang[i]
                 << "\" ! Barang tidak ditambahkan." << endl;
            resetWarna();
            return;
        }
    }

    // 3. Input Nama Barang (pakai getline agar boleh ada spasi)
    string namaBaru;
    cin.ignore(10000, '\n'); // buang sisa Enter dari input ID
    do {
        warna(WARNA_CYAN);
        cout << "Masukkan Nama Barang: ";
        resetWarna();
        getline(cin, namaBaru);
        if (namaBaru.empty()) {
            warna(WARNA_MERAH);
            cout << "Nama barang tidak boleh kosong!" << endl;
            resetWarna();
        }
    } while (namaBaru.empty());

    // 4. Input Stok Awal
    int stokBaru;
    warna(WARNA_CYAN);
    cout << "Masukkan Stok Awal: ";
    resetWarna();
    if (!(cin >> stokBaru) || stokBaru < 0) {
        cin.clear();
        while (cin.peek() != '\n' && cin.peek() != EOF) cin.get();
        warna(WARNA_MERAH);
        cout << "Stok harus angka dan tidak boleh negatif! Barang tidak ditambahkan." << endl;
        resetWarna();
        return;
    }

    // 5. Input Harga Barang
    int hargaBaru;
    warna(WARNA_CYAN);
    cout << "Masukkan Harga Barang (Rp): ";
    resetWarna();
    if (!(cin >> hargaBaru) || hargaBaru <= 0) {
        cin.clear();
        while (cin.peek() != '\n' && cin.peek() != EOF) cin.get();
        warna(WARNA_MERAH);
        cout << "Harga harus angka dan lebih dari 0! Barang tidak ditambahkan." << endl;
        resetWarna();
        return;
    }

    // 6. Simpan ke array paralel di posisi paling akhir
    idBarang[jumlahData]    = idBaru;
    namaBarang[jumlahData]  = namaBaru;
    stokBarang[jumlahData]  = stokBaru;
    hargaBarang[jumlahData] = hargaBaru;
    jumlahData++;

    // Simpan otomatis ke file CSV/Excel
    simpanDataExcel();

    // 7. Konfirmasi
    warna(WARNA_HIJAU);
    cout << "\nBarang berhasil ditambahkan!" << endl;
    resetWarna();
    cout << "ID Barang   : " << idBaru << endl;
    cout << "Nama Barang : " << namaBaru << endl;
    cout << "Stok        : " << stokBaru << endl;
    cout << "Harga       : Rp " << hargaBaru << endl;
    warna(WARNA_KUNING);
    cout << "Total jenis barang sekarang: " << jumlahData << endl;
    resetWarna();
}

void ubahStok() {
    bersihkanLayar();
    warna(WARNA_CYAN);
    cout << "======================================================================" << endl;
    warna(WARNA_PUTIH);
    cout << "                     UBAH / UPDATE STOK BARANG                        " << endl;
    warna(WARNA_CYAN);
    cout << "======================================================================" << endl;
    resetWarna();
    // fungsi ini diisi oleh Dimas

    // 1. Cek apakah gudang masih kosong
    if (jumlahData == 0) {
        warna(WARNA_MERAH);
        cout << "Data masih kosong!" << endl;
        resetWarna();
        return;
    }

    // 2. Cari barang berdasarkan ID
    string idCari;
    warna(WARNA_CYAN);
    cout << "Masukkan ID Barang: ";
    resetWarna();
    cin >> idCari;

    int posisi = -1; // artinya belum ditemukan
    for (int i = 0; i < jumlahData; i++) {
        if (idBarang[i] == idCari) {
            posisi = i;
            break;
        }
    }
    if (posisi == -1) {
        warna(WARNA_MERAH);
        cout << "Barang dengan ID " << idCari << " tidak ditemukan!" << endl;
        resetWarna();
        return;
    }

    // 3. Tampilkan data barang yang ditemukan
    warna(WARNA_PUTIH);
    cout << "\nNama Barang   : " << namaBarang[posisi] << endl;
    warna(WARNA_KUNING);
    cout << "Stok Saat Ini : " << stokBarang[posisi] << endl;
    resetWarna();

    // 4. Pilih jenis perubahan stok
    warna(WARNA_KUNING); cout << "\n1. "; resetWarna(); cout << "Tambah Stok (barang masuk)" << endl;
    warna(WARNA_KUNING); cout << "2. ";   resetWarna(); cout << "Kurangi Stok (barang keluar)" << endl;
    warna(WARNA_KUNING); cout << "3. ";   resetWarna(); cout << "Ganti Jumlah Stok" << endl;
    warna(WARNA_CYAN);
    cout << "Pilih opsi [1-3]: ";
    resetWarna();

    int jenis;
    if (!(cin >> jenis) || jenis < 1 || jenis > 3) {
        cin.clear(); // pulihkan cin jika user mengetik huruf
        while (cin.peek() != '\n' && cin.peek() != EOF) cin.get(); // buang sisa input
        warna(WARNA_MERAH);
        cout << "Pilihan tidak valid! Stok tidak diubah." << endl;
        resetWarna();
        return;
    }

    // 5. Masukkan jumlah
    int jumlah;
    warna(WARNA_CYAN);
    cout << "Masukkan jumlah: ";
    resetWarna();
    if (!(cin >> jumlah) || jumlah < 0) {
        cin.clear();
        while (cin.peek() != '\n' && cin.peek() != EOF) cin.get();
        warna(WARNA_MERAH);
        cout << "Jumlah harus angka dan tidak boleh negatif! Stok tidak diubah." << endl;
        resetWarna();
        return;
    }

    // 6. Proses perubahan stok
    if (jenis == 1) {
        stokBarang[posisi] += jumlah;
    } else if (jenis == 2) {
        if (jumlah > stokBarang[posisi]) {
            warna(WARNA_MERAH);
            cout << "Stok tidak mencukupi! Stok tidak diubah." << endl;
            resetWarna();
            return;
        }
        stokBarang[posisi] -= jumlah;
    } else {
        stokBarang[posisi] = jumlah;
    }

    // Simpan otomatis ke file CSV/Excel
    simpanDataExcel();

    warna(WARNA_HIJAU);
    cout << "\nStok berhasil diperbarui!" << endl;
    cout << "Stok Sekarang : " << stokBarang[posisi] << endl;
    resetWarna();
}

void hapusBarang() {
    bersihkanLayar();
    warna(WARNA_CYAN);
    cout << "======================================================================" << endl;
    warna(WARNA_PUTIH);
    cout << "                      HAPUS BARANG DARI GUDANG                        " << endl;
    warna(WARNA_CYAN);
    cout << "======================================================================" << endl;
    resetWarna();
    // fungsi ini diisi oleh Lidiya

    // 1. Cek apakah data masih kosong
    if (jumlahData == 0) {
        warna(WARNA_MERAH);
        cout << "Stok barang kosong." << endl;
        resetWarna();
        return;
    }

    // 2. Tampilkan daftar barang yang ada
    warna(WARNA_KUNING);
    cout << "\nDaftar Barang:\n";
    resetWarna();
    for (int i = 0; i < jumlahData; i++) {
        warna(WARNA_KUNING); cout << (i + 1) << ". ";
        warna(WARNA_CYAN);   cout << "[" << idBarang[i] << "] ";
        warna(WARNA_PUTIH);  cout << namaBarang[i];
        resetWarna();        cout << " | Stok: " << stokBarang[i]
                                  << " | Harga: Rp " << hargaBarang[i] << endl;
    }

    // 3. Pilih nomor urut barang yang akan dihapus
    int pilih;
    warna(WARNA_CYAN);
    cout << "\nPilih nomor barang yang dihapus: ";
    resetWarna();
    if (!(cin >> pilih)) {
        cin.clear();
        while (cin.peek() != '\n' && cin.peek() != EOF) cin.get();
        warna(WARNA_MERAH);
        cout << "Input harus berupa angka!" << endl;
        resetWarna();
        return;
    }

    if (pilih < 1 || pilih > jumlahData) {
        warna(WARNA_MERAH);
        cout << "Nomor tidak valid!" << endl;
        resetWarna();
        return;
    }

    int idx = pilih - 1;
    warna(WARNA_HIJAU);
    cout << "\"" << namaBarang[idx] << "\" berhasil dihapus." << endl;
    resetWarna();

    // 4. Geser elemen array ke kiri agar tidak ada lubang kosong
    for (int i = idx; i < jumlahData - 1; i++) {
        idBarang[i]    = idBarang[i + 1];
        namaBarang[i]  = namaBarang[i + 1];
        stokBarang[i]  = stokBarang[i + 1];
        hargaBarang[i] = hargaBarang[i + 1];
    }

    jumlahData--;

    // Simpan otomatis ke file CSV/Excel
    simpanDataExcel();

    // 5. Tampilkan daftar stok terbaru setelah penghapusan
    warna(WARNA_UNGU);
    cout << "\n==== STOK BARANG TERBARU ====" << endl;
    resetWarna();
    if (jumlahData == 0) {
        warna(WARNA_MERAH);
        cout << "Stok barang kosong." << endl;
        resetWarna();
    } else {
        for (int i = 0; i < jumlahData; i++) {
            warna(WARNA_KUNING); cout << (i + 1) << ". ";
            warna(WARNA_CYAN);   cout << "[" << idBarang[i] << "] ";
            warna(WARNA_PUTIH);  cout << namaBarang[i];
            resetWarna();        cout << " | Stok: " << stokBarang[i]
                                      << " | Harga: Rp " << hargaBarang[i] << endl;
        }
    }
}

void cariBarang() {
    bersihkanLayar();
    warna(WARNA_CYAN);
    cout << "======================================================================" << endl;
    warna(WARNA_PUTIH);
    cout << "                          PENCARIAN BARANG                            " << endl;
    warna(WARNA_CYAN);
    cout << "======================================================================" << endl;
    resetWarna();
    // fungsi ini diisi oleh Amir

    // 1. Cek apakah gudang masih kosong
    if (jumlahData == 0) {
        warna(WARNA_MERAH);
        cout << "Data barang masih kosong!" << endl;
        resetWarna();
        return;
    }

    // 2. Pilih metode pencarian
    cout << "Cari berdasarkan:" << endl;
    warna(WARNA_KUNING); cout << "1. "; resetWarna(); cout << "ID Barang" << endl;
    warna(WARNA_KUNING); cout << "2. "; resetWarna(); cout << "Nama Barang" << endl;
    warna(WARNA_CYAN);
    cout << "Pilih metode [1-2]: ";
    resetWarna();

    int metode;
    if (!(cin >> metode) || metode < 1 || metode > 2) {
        cin.clear();
        while (cin.peek() != '\n' && cin.peek() != EOF) cin.get();
        warna(WARNA_MERAH);
        cout << "Pilihan tidak valid!" << endl;
        resetWarna();
        return;
    }

    // 3. Proses pencarian berdasarkan pilihan
    bool ditemukan = false;

    if (metode == 1) {
        string idCari;
        warna(WARNA_CYAN);
        cout << "Masukkan ID Barang: ";
        resetWarna();
        cin >> idCari;

        for (int i = 0; i < jumlahData; i++) {
            if (idBarang[i] == idCari) {
                warna(WARNA_HIJAU);
                cout << "\n--- Barang Ditemukan ---" << endl;
                resetWarna();
                cout << "ID Barang   : " << idBarang[i] << endl;
                cout << "Nama Barang : " << namaBarang[i] << endl;
                cout << "Stok        : " << stokBarang[i] << endl;
                cout << "Harga       : Rp " << hargaBarang[i] << endl;
                ditemukan = true;
                break;
            }
        }
    } else {
        string namaCari;
        warna(WARNA_CYAN);
        cout << "Masukkan Nama Barang: ";
        resetWarna();
        cin.ignore(); // membersihkan karakter newline sebelum getline
        getline(cin, namaCari);

        warna(WARNA_HIJAU);
        cout << "\nHasil Pencarian:" << endl;
        resetWarna();
        for (int i = 0; i < jumlahData; i++) {
            // Menggunakan .find() agar pencarian kata kunci (parsial) tetap terbaca
            if (namaBarang[i].find(namaCari) != string::npos) {
                warna(WARNA_CYAN);  cout << "- [" << idBarang[i] << "] ";
                warna(WARNA_PUTIH); cout << namaBarang[i];
                resetWarna();       cout << " | Stok: " << stokBarang[i]
                                         << " | Harga: Rp " << hargaBarang[i] << endl;
                ditemukan = true;
            }
        }
    }

    // 4. Jika tidak ada data yang cocok
    if (!ditemukan) {
        warna(WARNA_MERAH);
        cout << "\nBarang yang dicari tidak ditemukan di gudang." << endl;
        resetWarna();
    }
}