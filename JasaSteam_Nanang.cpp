/*
Program Final Project
Mata Kuliah Pengenalan Pemrograman
Nama Project    : Jasa Steam Kendaraan (WIZLY STEAM)
Nama Mahasiswa  : Nanang Saepudin
NPM             : 2510631170011
Kelas           : 2025 B
*/

#include <iostream>  // library untuk input dan output
#include <iomanip>   // library untuk format tampilan seperti setw
using namespace std; // supaya tidak perlu menulis std::

// array string berisi nama layanan utama
string layanan[4] = {
    "Motor - Reguler", // layanan 1
    "Motor - Komplit", // layanan 2
    "Mobil - Reguler", // layanan 3
    "Mobil - Komplit"  // layanan 4
};

// array harga layanan utama (sesuai index)
int harga[4] = {15000, 35000, 30000, 50000};

// array string layanan tambahan
string layananTambahan[3] = {"Semir Ban", "Vacuum", "Fogging"};

// array harga layanan tambahan
int h_layananTambahan[3] = {5000, 10000, 15000};

// array penyimpanan riwayat transaksi
string listLayanan[100];    // menyimpan layanan yang dipilih
int listHarga[100];         // menyimpan harga layanan yang di pilih
string listnama[100];       // menyimpan nama pelanggan
string listplat[100];       // menyimpan plat motor pelanggan
string listtambahan[100];   // menyimpan layanan tambahan yang di pilih
int listhargatambahan[100]; // menyimpan harga untuk layanan tambahan

// variabel jumlah transaksi yang di masukkan
int jumlah = 0;

// variabel total pendapatan
int total = 0;

// fungsi menampilkan menu utama
void menu(){
    cout << "\n\n=============== MENU UTAMA ================\n";
    cout << "1. Input Pemesanan\n";       // menu input transaksi
    cout << "2. Pendapatan Hari Ini\n";   // menu ringkasan pendapatan
    cout << "3. Nota Semua Pembayaran\n"; // tampilkan semua nota
    cout << "4. Hapus Transaksi\n";       // hapus satu transaksi
    cout << "5. Reset Transaksi\n";       // hapus semua transaksi
    cout << "6. Keluar\n";                // keluar program
    cout << "Pilih menu (1-6) : ";
}

// fungsi untuk mencetak nota transaksi
void cetakStruk(string layananDipilih, int hargaLayanan, int nomor, string namaPelanggan, string platNomor, int biayaTambahan){
    cout << "\n============= NOTA PEMBAYARAN =============\n";
    cout << "No. Transaksi : " << nomor << endl;            // nomor transaksi
    cout << "Nama          : " << namaPelanggan << endl;    // nama pelanggan
    cout << "Plat Motor    : " << platNomor << endl;        // plat nomor
    cout << "Layanan       : " << layananDipilih << endl;   // layanan dipilih
    cout << "Harga         : Rp." << hargaLayanan << endl;  // harga layanan
    cout << "Tambahan      : Rp." << biayaTambahan << endl; // biaya tambahan

    int totalbayar = hargaLayanan + biayaTambahan; // hitung total bayar

    cout << "-------------------------------------------\n";
    cout << "Total Bayar   : Rp." << totalbayar << endl; // tampilkan total
    cout << "===========================================\n";
    cout << "Terima kasih telah menggunakan layanan kami\n";
}

// fungsi untuk menginput transaksi baru
void inputTransaksi(){
    string nama, plat;            // untuk menyimpan input nama dan plat
    int pilih, pilihTambahan = 0; // untuk menyimpan layanan dan layanan tambahan
    int total_Tambahan = 0;       // total biaya tambahan
    string add;                   // pilihan y/n

    cout << "\n-------------------------------------------\n";
    cout << "-------- FORMAT PEMESANAN LAYANAN ---------\n";
    cout << "-------------------------------------------\n";

    cin.ignore(); // buang buffer newline
    cout << "Masukkan Nama       : ";
    getline(cin, nama); // input nama pelanggan

    cout << "Masukkan Plat Nomor : ";
    getline(cin, plat); // input plat kendaraan

    do{
        // menampilkan menu yang tersedia
        cout << "\n=== Pilih Menu Layanan ===\n";
        for (int i = 0; i < 4; i++){
            cout << i + 1 << ". " << layanan[i] << " - Rp." << harga[i] << endl;
        }

        // memilih layanan
        string input;
        cout << "Pilih layanan (1-4) : ";
        cin >> input;

        // validasi input harus angka
        if (!isdigit(input[0])){
            cout << "Pilihan tidak valid!\n";
            continue;
        }

        pilih = input[0] - '0'; // konversi char → int
    } while (pilih < 1 || pilih > 4); // ulang kalau tidak 1–4

    // khusus untuk layanan Motor Reguler (1) & Mobil Reguler (3)
    if (pilih == 1 || pilih == 3){
        while (true){
            cout << "\nMau Layanan Tambahan? (y/n): ";
            cin >> add;

            // kalau y → masuk menu tambahan
            if (add == "y" || add == "Y"){
                while (true){
                    cout << "\n=== Pilihan Layanan Tambahan ===\n";
                    for (int i = 0; i < 3; i++) {
                        cout << i + 1 << ". " << layananTambahan[i] << " - Rp." << h_layananTambahan[i] << endl;
                    }

                    string inputTambahan;
                    cout << "Pilih Layanan Tambahan (1-3): ";
                    cin >> inputTambahan;

                    // validasi input angka
                    if (!isdigit(inputTambahan[0])){
                        cout << "Pilihan tidak valid!\n";
                        continue;
                    }

                    pilihTambahan = inputTambahan[0] - '0';

                    // cek input 1–3
                    if (pilihTambahan >= 1 && pilihTambahan <= 3){
                        total_Tambahan = h_layananTambahan[pilihTambahan - 1];
                        break; // selesai pilih tambahan
                    }
                    else{
                        cout << "Pilihan tidak ada!\n";
                    }
                }
                break; // keluar dari y/n loop
            }
            else if (add == "n" || add == "N"){
                total_Tambahan = 0; // tanpa tambahan
                pilihTambahan = 0;
                break;
            }
            else{
                cout << "Input tidak valid!\n"; // kalau bukan y/n
            }
        }
    }

    // untuk menyimpan inputan ke array
    listnama[jumlah] = nama;
    listplat[jumlah] = plat;
    listLayanan[jumlah] = layanan[pilih - 1];
    listHarga[jumlah] = harga[pilih - 1];
    listhargatambahan[jumlah] = total_Tambahan;

    // simpan nama tambahan atau "-"
    listtambahan[jumlah] = (pilihTambahan > 0 ? layananTambahan[pilihTambahan - 1] : "-");

    cout << "-------------------------------------------\n";

    // cetak struk transaksi
    cetakStruk(layanan[pilih - 1], harga[pilih - 1], jumlah + 1, nama, plat, total_Tambahan);

    jumlah++; // tambah jumlah transaksi
}

// menampilkan total pendapatan hari ini
void ringkasan(){
    cout << "\n\n-------------------------------------------------------------------------\n";
    cout << "--------------------------- TOTAL PENDAPATAN ----------------------------\n";
    cout << "-------------------------------------------------------------------------\n";

    // jika belum ada transaksi
    if (jumlah == 0){
        cout << "Belum ada transaksi!\nPendapatan Rp.0\n";
        return;
    }

    total = 0; // reset total

    // menampilkan tabel pendapatan
    cout << left << setw(5) << "No"
        << setw(25) << "Nama"
        << setw(20) << "Layanan"
        << setw(15) << "Tambahan"
        << setw(12) << "Total" << endl;

    cout << "-------------------------------------------------------------------------\n";

    // tampilkan semua transaksi
    for (int i = 0; i < jumlah; i++){
        int totalsemua = listHarga[i] + listhargatambahan[i];
        total += totalsemua;

        cout << left << setw(5) << i + 1
            << setw(25) << listnama[i]
            << setw(20) << listLayanan[i]
            << setw(15) << listtambahan[i]
            << "Rp." << totalsemua << endl;
    }

    cout << "-------------------------------------------------------------------------\n";
    cout << "Total pendapatan: Rp." << total << endl; // tampilkan total akhir
}

// menampilkan seluruh nota transaksi
void struk(){
    cout << "\n\n-------------------------------------------\n";
    cout << "--------- SEMUA NOTA PEMBAYARAN -----------\n";
    cout << "-------------------------------------------\n\n";

    // apabila belum ada transaksi
    if (jumlah == 0){
        cout << "Tidak ada transaksi.\n";
        return;
    }

    // tampilkan semua nota
    for (int i = 0; i < jumlah; i++){
        cout << "----------------- NOTA " << i + 1 << " ------------------\n";
        cout << "Nama                  : " << listnama[i] << endl;
        cout << "Plat Motor            : " << listplat[i] << endl;
        cout << "Layanan               : " << listLayanan[i] << endl;
        cout << "Harga                 : Rp." << listHarga[i] << endl;
        cout << "Layanan Tambahan      : Rp." << listhargatambahan[i] << endl;
        cout << "-------------------------------------------\n";
    }
}

// fungsi untuk menghapus satu transaksi
void hapusTransaksi(){
    int nomor;
    string hapus;

    // apabila belum ada transaksi
    if (jumlah == 0){
        cout << "Belum ada transaksi!\n";
        return;
    }

    // tampilkan daftar transaksi
    cout << "\n===================== DAFTAR TRANSAKSI =====================\n";
    cout << left; // rata kiri (biar hasilnya rapi)
    cout << setw(5) << "No"
        << setw(20) << "Nama"
        << setw(25) << "Layanan"
        << "Tambahan" << endl;

    cout << "------------------------------------------------------------\n";

    for (int i = 0; i < jumlah; i++){
        cout << setw(5) << i + 1
            << setw(20) << listnama[i]
            << setw(25) << listLayanan[i];

        if (listtambahan[i] != "-"){
            cout << listtambahan[i];
        }
        else {
            cout << "-";
        }

        cout << endl;
    }
    cout << "------------------------------------------------------------\n";

    cout << endl;

    while (true){
        cout << "Apakah ingin menghapus? (y/n) : ";
        cin >> hapus;

        if (hapus == "y" || hapus == "Y"){
            // validasi input angka
            do{
                string nomor1;
                cout << "Masukkan nomor transaksi yang ingin dihapus: ";
                cin >> nomor1;

                if (!isdigit(nomor1[0])){
                    cout << "Input tidak valid!\n";
                    continue;
                }

                nomor = nomor1[0] - '0';

                // jika nomor tidak valid
                if (nomor < 1 || nomor > jumlah){
                    cout << "Nomor tidak valid!\n";
                    continue;
                }

            } while (nomor < 1 || nomor > jumlah);
            break;
        }
        else if (hapus == "n" || hapus == "N"){
            cout << "Menghapus transaksi dibatalkan\n";
            return;
        }
        else{
            cout << "Input tidak valid, harus memilih y/n saja!\n";
        }
    }

    // Menggeser data setelah elemen yang dihapus
    // Mulai dari indeks data yang ingin dihapus (nomor - 1)
    // sampai elemen sebelum yang terakhir (jumlah - 1)
    for (int i = nomor - 1; i < jumlah - 1; i++){

        // Setiap data digeser dan elemen ke-i diisi dengan elemen ke-(i+1)
        listnama[i] = listnama[i + 1];                   // Geser nama
        listplat[i] = listplat[i + 1];                   // Geser plat nomor
        listLayanan[i] = listLayanan[i + 1];             // Geser jenis layanan
        listHarga[i] = listHarga[i + 1];                 // Geser harga layanan
        listtambahan[i] = listtambahan[i + 1];           // Geser layanan tambahan
        listhargatambahan[i] = listhargatambahan[i + 1]; // Geser harga layanan tambahan
    }

    jumlah--; // kurangi jumlah transaksi
    cout << "Transaksi berhasil dihapus!\n";
}

// function untuk menghapus semua transaksi
void resetTransaksi(){
    string yakin;

    if (jumlah == 0){
        cout << "Tidak ada transaksi untuk direset!\n";
        return;
    }

    // konfirmasi hapus semua data
    while (true){
        cout << "Apakah Anda yakin ingin menghapus SEMUA transaksi? (y/n): ";
        cin >> yakin;

        if (yakin == "y" || yakin == "Y"){
            jumlah = 0; // hapus semua transaksi
            cout << "SEMUA transaksi berhasil direset!\n";
            break;
        }
        else if (yakin == "n" || yakin == "N"){
            cout << "Reset dibatalkan.\n";
            break;
        }
        else{
            cout << "Input tidak valid! Silakan ulangi.\n";
        }
    }
}

// main utama atau program utama
int main(){
    // judul
    cout << "\n===========================================\n";
    cout << "=============== WIZLY STEAM ===============\n";
    cout << "===========================================\n";

    string pilih_menu; // variabel menu

    // loop menu utama sampai user memilih 6 (keluar)
    while (pilih_menu != "6"){
        menu();            // tampil menu
        cin >> pilih_menu; // input menu
        cout << "===========================================\n";

        if (pilih_menu == "1"){
            inputTransaksi(); // input transaksi baru
        }
        else if (pilih_menu == "2"){
            ringkasan(); // tampilkan pendapatan
        }
        else if (pilih_menu == "3"){
            struk(); // tampilkan semua nota
        }
        else if (pilih_menu == "4"){
            hapusTransaksi(); // hapus satu transaksi
        }
        else if (pilih_menu == "5"){
            resetTransaksi(); // hapus semua transaksi
        }
        else if (pilih_menu == "6"){
            cout << "Keluar..\n"; // keluar program
        }
        else{
            cout << "Menu tidak tersedia!\n"; // jika tidak 1–6
        }
    }

    return 0; // program selesai
}
