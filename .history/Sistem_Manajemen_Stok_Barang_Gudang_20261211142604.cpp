#include <iostream>
#include <cstdlib> // "Diperlukan untuk system ("cls")"
#include <cstdio> // "Diperlukan untuk EOF"
#include <string> // "Diperlukan untuk string"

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
}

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
        // fungsi ini di isi sama Dimas

        // 1. Cek apakah gudang masih kosong
        if (jumlahData == 0) {
            cout<<"Data masih kosong!"<< endl;
            return;
        }

        // 2.Cari barang berdasarkan ID
        string idCari;
        cout<<"Masukkan ID Barang: ";
        cin >> idCari;

        int posisi = -1; // artinya belum ditemukan
        for (int i = 0; i < jumlahData; i++) {
            if (idBarang[i] == idCari) {
                posisi = i;
                break;
            }
        }
        if (posisi == -1) {
            cout<<"Barang dengan ID "<<idCari<<" tidak ditemukan!"<< endl;
            return;
        }

        //3. Tampilkan data barang yang ditemukan
        cout<<"\nNama Barang: "<<namaBarang[posisi]<<endl;
        cout<<"Stok Saat Ini: "<<stokBarang[posisi]<<endl;

        //4.Pilih jenis perubahan stok
        cout<<"\n1. Tambah Stok (barang masuk)"<<endl;
        cout<<"2. Kurangi Stok (barang keluar)"<<endl;
        cout<<"3. Ganti Jumlah Stok"<<endl;
        cout<<"Pilih opsi [1-3]: ";

        int jenis;
         if (!(cin >> jenis) || jenis < 1 || jenis > 3) {
            cin.clear(); // pulihkan cin jika user mengetik huruf
            while (cin.peek() != '\n' && cin.peek() != EOF) cin.get(); // buang sisa input
            cout<< "Pilihan tidak valid! Stok tidak diubah." <<endl;
            return;
        }

        //5. Masukkan jumlah 
        int jumlah;
        cout<<"Masukkan jumlah: ";
        if (!(cin >> jumlah) || jumlah < 0) {
            cin.clear();
            while (cin.peek() != '\n' && cin.peek() != EOF) cin.get();
            cout<< "Jumlah harus angka dan tidak boleh negatif! Stok tidak diubah." <<endl;
            return;
        }

        //6.Progres perubahan stok
        if (jenis == 1) {
        stokBarang[posisi] += jumlah;
        } else if (jenis == 2) {
        if (jumlah > stokBarang[posisi]) {
            cout<< "Stok tidak mencukupi! Stok tidak diubah." <<endl;
            return;
        }
        stokBarang[posisi] -= jumlah;
        } else {
        stokBarang[posisi] = jumlah;

    }

    cout<< "\nStok berhasil diperbarui!" <<endl;
    cout<< "Stok Sekarang : " << stokBarang[posisi] <<endl;

    }

    void hapusBarang() {
    system("cls");
    cout << "==== HAPUS BARANG DARI GUDANG ====" << endl;

    // 1. Cek apakah data masih kosong
    if (jumlahData == 0) {
        cout << "Stok barang kosong." << endl;
        return;
    }

    // 2. Tampilkan daftar barang yang ada
    cout << "\nDaftar Barang:\n";
    for (int i = 0; i < jumlahData; i++) {
        cout << (i + 1) << ". [" << idBarang[i] << "] " << namaBarang[i]
             << " | Stok: " << stokBarang[i]
             << " | Harga: " << hargaBarang[i] << endl;
    }

    // 3. Pilih nomor urut barang yang akan dihapus
    int pilih;
    cout << "\nPilih nomor barang yang dihapus: ";
    if (!(cin >> pilih)) {
        cin.clear();
        while (cin.peek() != '\n' && cin.peek() != EOF) cin.get();
        cout << "Input harus berupa angka!" << endl;
        return;
    }

    if (pilih < 1 || pilih > jumlahData) {
        cout << "Nomor tidak valid!" << endl;
        return;
    }

    int idx = pilih - 1;
    cout << "\"" << namaBarang[idx] << "\" berhasil dihapus." << endl;

    // 4. Geser elemen array ke kiri agar tidak ada lubang kosong
    for (int i = idx; i < jumlahData - 1; i++) {
        idBarang[i] = idBarang[i + 1];
        namaBarang[i] = namaBarang[i + 1];
        stokBarang[i] = stokBarang[i + 1];
        hargaBarang[i] = hargaBarang[i + 1];
    }

    jumlahData--;

    // 5. Tampilkan daftar stok terbaru setelah penghapusan
    cout << "\n==== STOK BARANG TERBARU ====" << endl;
    if (jumlahData == 0) {
        cout << "Stok barang kosong." << endl;
    } else {
        for (int i = 0; i < jumlahData; i++) {
            cout << (i + 1) << ". [" << idBarang[i] << "] " << namaBarang[i]
                 << " | Stok: " << stokBarang[i]
                 << " | Harga: " << hargaBarang[i] << endl;
        }
    }
}

    

    void cariBarang() {
        system("cls");
        cout<< "==== PENCARIAN BARANG ====" <<endl;
        cout<< "(Fungsi ini nanti diisi oleh Amir)" <<endl;
    }