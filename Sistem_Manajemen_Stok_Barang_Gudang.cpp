#include <iostream>
#include <cstdlib> // "Diperlukan untuk system ("cls")"

using namespace std;

// ---- Deklarasi Global/Keseluruhan & Array ----
// (VOID = Kosong / tidak ada)
const int MAX_BARANG = 500; // Kapasitas Maksimum Gudang [Kelompok 3]

string idBarang[MAX_BARANG];
string namaBarang[MAX_BARANG];
int stokBarang[MAX_BARANG];
int hargaBarang[MAX_BARANG];
int jumlahData = 0; // Menghitung Jumlah Barang Saat Ini

// --- Prototipe Fungsi (Kerangka Modul FINAL Project) ---
void tampilkanData();
void tambahBarang();
void ubahStok();
void hapusBarang();
void cariBarang();

int main(){
    int pilihan;
    // Kita pakai Perulangan do-while: Menu-nya akan terus berulang hingga user memilih keluar
    do {
        system("cls"); // Digunakan untuk membersihkan layar terminal / CMD, setiap balik ke menu
        cout<< "=============================================="<<endl;
        cout<< "   SISTEM MANAJEMEN STOK BARANG GUDANG   "<<endl;
        cout<< "=============================================="<<endl;
        cout<< "1. Lihat Daftar Barang"<<endl;
        cout<< "2. Tambah Barang Baru"<<endl;
        cout<< "3. Ubah / Update Stok Barang"<<endl;
        cout<< "4. Hapus Barang Gudang"<<endl;
        cout<< "5. Cari Barang Gudang"<<endl;
        cout<< "6. Keluar Program"<<endl;
        cout<< "-----------------------------------------------"<<endl;
        cout<< "Pilih menu [1-6]: ";
        cin >> pilihan;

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
                cout<<"\nTerima kasih telah menggunakan program ini!"<<endl;
                break;
            default:
                cout<< "\nPilihan tidak valid! Silahkan coba lagi.";
                break;
        }
    
        // Ini adalah Jeda agar user bisa membaca pesan sebelum layar dibersihkan lagi
        if (pilihan != 6) {
        cout<<"\n Tekan Enter untuk kembali ke Menu....";
        cin.ignore(); // berguna untuk membersihkan sisa Enter dari input sebelumnya
        cin.get(); // berguna untuk menahan program sampai user menekan Enter
        }

    } while (pilihan != 6);

    return 0;

    // ---- Implementasi Fungsi Kosong (VOID) [Placeholder] ----

    void tampilkanData() {
        system("cls");
        cout<< "==== DAFTAR STOK BARANG GUDANG ====" <<endl;
        cout<< "(Fungsi ini nanti diisi oleh Akbar)" <<endl;
    }

    void tambahBarang() {
        system("cls");
        cout<< "==== TAMBAH BARANG BARU ====" <<endl;
        cout<< "(Fungsi ini nanti diisi oleh Rauf)" <<endl;
    }

    void ubahStok() {
        system("cls");
        cout<< "==== UBAH / UPDATE STOK BARANG ====" <<endl;
        cout<< "(Fungsi ini nanti diisi oleh Dimas)" <<endl;
    }

    void hapusBarang() {
        system("cls");
        cout<< "==== HAPUS BARANG DARI GUDANG ====" <<endl;
        cout<< "(Fungsi ini nanti diisi oleh Lidiya)" <<endl;
    }

    void cariBarang() {
        system("cls");
        cout<< "==== PENCARIAN BARANG ====" <<endl;
        cout<< "(Fungsi ini nanti diisi oleh Amir)" <<endl;
    }
}