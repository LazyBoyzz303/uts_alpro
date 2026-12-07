#include <iostream>
#include <iomanip>
#include <string>
#include <limits>

using namespace std;

// ============================================================================
// BAGIAN 1: PARENT CLASS - PelangganAir
// Menyimpan atribut bersama, tarif progresif, getter/setter, dan detail data.
// ============================================================================
class PelangganAir {
protected:
    string nomorPelanggan;
    string namaPelanggan;
    int meterAwal;
    int meterAkhir;
    int pemakaian;
    double administrasi;
    double totalTagihan;
    string statusPembayaran; // "Belum Lunas" atau "Lunas"

    static constexpr double TARIF_TINGKAT_1 = 2500.0; // 0 - 10 m3
    static constexpr double TARIF_TINGKAT_2 = 4000.0; // 11 - 20 m3
    static constexpr double TARIF_TINGKAT_3 = 6000.0; // > 20 m3
    static constexpr double BIAYA_ADMIN     = 7500.0;

    // Fitur Wajib 2: Menghitung biaya pemakaian berdasarkan tarif progresif
    double hitungBiayaPemakaian() const {
        if (pemakaian <= 10) {
            return pemakaian * TARIF_TINGKAT_1;
        } else if (pemakaian <= 20) {
            return (10 * TARIF_TINGKAT_1) + ((pemakaian - 10) * TARIF_TINGKAT_2);
        } else {
            return (10 * TARIF_TINGKAT_1) + (10 * TARIF_TINGKAT_2) + ((pemakaian - 20) * TARIF_TINGKAT_3);
        }
    }

public:
    PelangganAir(string nomor, string nama, int mAwal, int mAkhir, string statusBayar = "Belum Lunas")
        : nomorPelanggan(nomor),
          namaPelanggan(nama),
          meterAwal(mAwal),
          meterAkhir(mAkhir),
          pemakaian(mAkhir - mAwal),
          administrasi(BIAYA_ADMIN),
          totalTagihan(0.0),
          statusPembayaran(statusBayar) {}

    virtual ~PelangganAir() {}

    virtual void hitungTagihan() = 0;
    virtual double getDenda() const = 0;
    virtual string getJenisPelanggan() const = 0;

    string getNomorPelanggan() const { return nomorPelanggan; }
    string getNamaPelanggan() const { return namaPelanggan; }
    int getMeterAwal() const { return meterAwal; }
    int getMeterAkhir() const { return meterAkhir; }
    int getPemakaian() const { return pemakaian; }
    double getAdministrasi() const { return administrasi; }
    double getTotalTagihan() const { return totalTagihan; }
    string getStatusPembayaran() const { return statusPembayaran; }

    // Fitur Wajib 4 (bagian perubahan meter & hitung ulang)
    bool ubahMeterAkhir(int meterAkhirBaru) {
        if (meterAkhirBaru < meterAwal) {
            return false;
        }
        meterAkhir = meterAkhirBaru;
        pemakaian = meterAkhir - meterAwal;
        hitungTagihan();
        return true;
    }

    // Fitur Wajib 5 (bagian perubahan status pembayaran)
    void ubahStatusPembayaran(const string& statusBaru) {
        statusPembayaran = statusBaru;
    }

    void tampilkanDetail() const {
        cout << "Nomor Pelanggan   : " << nomorPelanggan << "\n"
             << "Nama Pelanggan    : " << namaPelanggan << "\n"
             << "Jenis Pelanggan   : " << getJenisPelanggan() << "\n"
             << "Meter Awal/Akhir  : " << meterAwal << " -> " << meterAkhir << " m3\n"
             << "Pemakaian         : " << pemakaian << " m3\n"
             << "Biaya Pemakaian   : Rp" << fixed << setprecision(0) << hitungBiayaPemakaian() << "\n"
             << "Administrasi      : Rp" << administrasi << "\n"
             << "Denda             : Rp" << getDenda() << "\n"
             << "Total Tagihan     : Rp" << totalTagihan << "\n"
             << "Status Pembayaran : " << statusPembayaran << "\n";
    }
};

// ============================================================================
// BAGIAN 2: CHILD CLASS - PelangganTepatWaktu & PelangganTerlambat
// Menerapkan inheritance dan aturan denda masing-masing.
// ============================================================================
class PelangganTepatWaktu : public PelangganAir {
public:
    PelangganTepatWaktu(string nomor, string nama, int mAwal, int mAkhir, string statusBayar = "Belum Lunas")
        : PelangganAir(nomor, nama, mAwal, mAkhir, statusBayar) {
        hitungTagihan();
    }

    void hitungTagihan() override {
        pemakaian = meterAkhir - meterAwal;
        totalTagihan = hitungBiayaPemakaian() + administrasi;
    }

    double getDenda() const override {
        return 0.0;
    }

    string getJenisPelanggan() const override {
        return "Tepat Waktu";
    }
};

class PelangganTerlambat : public PelangganAir {
private:
    static constexpr double PERSEN_DENDA = 0.05;
    double denda;

public:
    PelangganTerlambat(string nomor, string nama, int mAwal, int mAkhir, string statusBayar = "Belum Lunas")
        : PelangganAir(nomor, nama, mAwal, mAkhir, statusBayar), denda(0.0) {
        hitungTagihan();
    }

    void hitungTagihan() override {
        pemakaian = meterAkhir - meterAwal;
        double biayaPemakaian = hitungBiayaPemakaian();
        denda = biayaPemakaian * PERSEN_DENDA;
        totalTagihan = biayaPemakaian + administrasi + denda;
    }

    double getDenda() const override {
        return denda;
    }

    string getJenisPelanggan() const override {
        return "Terlambat";
    }
};

// ============================================================================
// BAGIAN 3: FUNGSI VALIDASI INPUT
// Menangani input angka, nilai minimum, non-angka, dan teks kosong.
// ============================================================================
int bacaAngkaValid(const string& pesan, int nilaiMinimum) {
    int angka;
    while (true) {
        cout << pesan;
        if (cin >> angka && angka >= nilaiMinimum) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return angka;
        }
        cout << "[Error] Masukan harus berupa angka bulat >= " << nilaiMinimum << ".\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

string bacaTeksTidakKosong(const string& pesan) {
    string teks;
    while (true) {
        cout << pesan;
        getline(cin, teks);
        if (!teks.empty()) {
            return teks;
        }
        cout << "[Error] Masukan tidak boleh kosong.\n";
    }
}

// ============================================================================
// BAGIAN 4: CLASS PENGELOLA - TagihanManager
// Tiap fitur dipisahkan ke method tersendiri di dalam class pengelola.
// ============================================================================
class TagihanManager {
private:
    static const int KAPASITAS_MAKS = 50;
    PelangganAir* daftarPelanggan[KAPASITAS_MAKS];
    int jumlahData;

    int cariIndeksPelanggan(const string& nomor) const {
        for (int i = 0; i < jumlahData; i++) {
            if (daftarPelanggan[i]->getNomorPelanggan() == nomor) {
                return i;
            }
        }
        return -1;
    }

public:
    TagihanManager() : jumlahData(0) {
        for (int i = 0; i < KAPASITAS_MAKS; i++) {
            daftarPelanggan[i] = nullptr;
        }
    }

    ~TagihanManager() {
        for (int i = 0; i < jumlahData; i++) {
            delete daftarPelanggan[i];
            daftarPelanggan[i] = nullptr;
        }
    }

    // --- FITUR 1: Menambahkan pelanggan ---
    void tambahPelanggan() {
        cout << "\n--- TAMBAH DATA PELANGGAN AIR ---\n";
        if (jumlahData >= KAPASITAS_MAKS) {
            cout << "[Gagal] Kapasitas array penuh (maksimal " << KAPASITAS_MAKS << " pelanggan).\n";
            return;
        }

        string nomor = bacaTeksTidakKosong("Nomor Pelanggan (contoh P001) : ");
        if (cariIndeksPelanggan(nomor) != -1) {
            cout << "[Gagal] Nomor pelanggan '" << nomor << "' sudah digunakan (duplikat ditolak).\n";
            return;
        }

        string nama = bacaTeksTidakKosong("Nama Pelanggan                : ");
        int mAwal   = bacaAngkaValid("Meter Awal (m3)               : ", 0);
        int mAkhir  = bacaAngkaValid("Meter Akhir (m3)              : ", mAwal);

        int tipe;
        while (true) {
            tipe = bacaAngkaValid("Status Ketepatan (1 = Tepat Waktu, 2 = Terlambat): ", 1);
            if (tipe == 1 || tipe == 2) break;
            cout << "[Error] Pilihan tidak valid, masukkan 1 atau 2.\n";
        }

        int bayar;
        while (true) {
            bayar = bacaAngkaValid("Status Pembayaran (1 = Belum Lunas, 2 = Lunas)   : ", 1);
            if (bayar == 1 || bayar == 2) break;
            cout << "[Error] Pilihan tidak valid, masukkan 1 atau 2.\n";
        }
        string statusBayar = (bayar == 2) ? "Lunas" : "Belum Lunas";

        if (tipe == 1) {
            daftarPelanggan[jumlahData] = new PelangganTepatWaktu(nomor, nama, mAwal, mAkhir, statusBayar);
        } else {
            daftarPelanggan[jumlahData] = new PelangganTerlambat(nomor, nama, mAwal, mAkhir, statusBayar);
        }

        cout << "\n[Sukses] Pelanggan berhasil ditambahkan:\n";
        daftarPelanggan[jumlahData]->tampilkanDetail();
        jumlahData++;
    }

    // --- FITUR 2: Menghitung pemakaian, tarif progresif & hitung ulang ---
    void prosesDanHitungUlang() {
        cout << "\n--- HITUNG ULANG & KLASIFIKASI TARIF PROGRESIF ---\n";
        if (jumlahData == 0) {
            cout << "[Info] Data pelanggan masih kosong.\n";
            return;
        }

        for (int i = 0; i < jumlahData; i++) {
            daftarPelanggan[i]->hitungTagihan();
        }

        string daftarKategori[2] = {"Tepat Waktu", "Terlambat"};
        for (int k = 0; k < 2; k++) {
            int tingkat1 = 0, tingkat2 = 0, tingkat3 = 0;
            for (int i = 0; i < jumlahData; i++) {
                if (daftarPelanggan[i]->getJenisPelanggan() == daftarKategori[k]) {
                    int pakai = daftarPelanggan[i]->getPemakaian();
                    if (pakai <= 10) {
                        tingkat1++;
                    } else if (pakai <= 20) {
                        tingkat2++;
                    } else {
                        tingkat3++;
                    }
                }
            }
            cout << "Kategori " << daftarKategori[k] << ":\n"
                 << "  - Tingkat 1 (0-10 m3)  : " << tingkat1 << " pelanggan\n"
                 << "  - Tingkat 2 (11-20 m3) : " << tingkat2 << " pelanggan\n"
                 << "  - Tingkat 3 (>20 m3)   : " << tingkat3 << " pelanggan\n";
        }
        cout << "[Sukses] Seluruh tagihan pelanggan telah dihitung ulang.\n";
    }

    // --- FITUR 3: Mencari pelanggan ---
    void cariPelanggan() const {
        cout << "\n--- CARI DATA PELANGGAN ---\n";
        if (jumlahData == 0) {
            cout << "[Info] Data pelanggan masih kosong.\n";
            return;
        }

        string nomor = bacaTeksTidakKosong("Masukkan Nomor Pelanggan: ");
        int idx = cariIndeksPelanggan(nomor);
        if (idx == -1) {
            cout << "[Info] Data pelanggan dengan nomor '" << nomor << "' tidak ditemukan.\n";
        } else {
            cout << "\n[Ditemukan]\n";
            daftarPelanggan[idx]->tampilkanDetail();
        }
    }

    // --- FITUR 4: Mengubah meter akhir dan menghitung ulang ---
    void ubahMeterPelanggan() {
        cout << "\n--- UBAH METER AKHIR & HITUNG ULANG ---\n";
        if (jumlahData == 0) {
            cout << "[Info] Data pelanggan masih kosong.\n";
            return;
        }

        string nomor = bacaTeksTidakKosong("Masukkan Nomor Pelanggan: ");
        int idx = cariIndeksPelanggan(nomor);
        if (idx == -1) {
            cout << "[Info] Data pelanggan dengan nomor '" << nomor << "' tidak ditemukan.\n";
            return;
        }

        cout << "Meter awal saat ini : " << daftarPelanggan[idx]->getMeterAwal() << " m3\n";
        cout << "Meter akhir saat ini: " << daftarPelanggan[idx]->getMeterAkhir() << " m3\n";

        int mAkhirBaru = bacaAngkaValid("Masukkan Meter Akhir baru: ", daftarPelanggan[idx]->getMeterAwal());
        if (daftarPelanggan[idx]->ubahMeterAkhir(mAkhirBaru)) {
            cout << "\n[Sukses] Meter akhir diubah dan tagihan dihitung ulang:\n";
            daftarPelanggan[idx]->tampilkanDetail();
        } else {
            cout << "[Gagal] Meter akhir baru tidak boleh lebih kecil dari meter awal.\n";
        }
    }

    // --- FITUR 5: Mengubah status pembayaran ---
    void ubahStatusBayarPelanggan() {
        cout << "\n--- UBAH STATUS PEMBAYARAN ---\n";
        if (jumlahData == 0) {
            cout << "[Info] Data pelanggan masih kosong.\n";
            return;
        }

        string nomor = bacaTeksTidakKosong("Masukkan Nomor Pelanggan: ");
        int idx = cariIndeksPelanggan(nomor);
        if (idx == -1) {
            cout << "[Info] Data pelanggan dengan nomor '" << nomor << "' tidak ditemukan.\n";
            return;
        }

        cout << "Status pembayaran saat ini: " << daftarPelanggan[idx]->getStatusPembayaran() << "\n";
        int st;
        while (true) {
            st = bacaAngkaValid("Status baru (1 = Belum Lunas, 2 = Lunas): ", 1);
            if (st == 1 || st == 2) break;
            cout << "[Error] Pilihan tidak valid, masukkan 1 atau 2.\n";
        }

        daftarPelanggan[idx]->ubahStatusPembayaran(st == 2 ? "Lunas" : "Belum Lunas");
        cout << "\n[Sukses] Status pembayaran berhasil diubah:\n";
        daftarPelanggan[idx]->tampilkanDetail();
    }

    // --- FITUR 6: Menampilkan seluruh pelanggan ---
    void tampilkanSeluruhPelanggan() const {
        cout << "\n--- DAFTAR SELURUH PELANGGAN AIR (" << jumlahData << "/" << KAPASITAS_MAKS << ") ---\n";
        if (jumlahData == 0) {
            cout << "[Info] Belum ada data pelanggan yang tersimpan.\n";
            return;
        }

        cout << left << setw(9)  << "No.Pel"
             << setw(18) << "Nama Pelanggan"
             << setw(14) << "Kategori"
             << right << setw(8)  << "Pakai"
             << setw(11) << "Admin"
             << setw(11) << "Denda"
             << setw(13) << "Total"
             << "  " << left << setw(12) << "Status" << "\n";
        cout << string(96, '-') << "\n";

        for (int i = 0; i < jumlahData; i++) {
            PelangganAir* p = daftarPelanggan[i];
            cout << left << setw(9)  << p->getNomorPelanggan()
                 << setw(18) << p->getNamaPelanggan().substr(0, 17)
                 << setw(14) << p->getJenisPelanggan()
                 << right << setw(6)  << p->getPemakaian() << "m3"
                 << setw(11) << fixed << setprecision(0) << p->getAdministrasi()
                 << setw(11) << p->getDenda()
                 << setw(13) << p->getTotalTagihan()
                 << "  " << left << setw(12) << p->getStatusPembayaran() << "\n";
        }
    }

    // --- FITUR 7: Menghitung total pemakaian dan pendapatan ---
    void tampilkanTotalPemakaianDanPendapatan() const {
        cout << "\n--- TOTAL PEMAKAIAN DAN PENDAPATAN ---\n";
        if (jumlahData == 0) {
            cout << "[Info] Data masih kosong.\n";
            return;
        }

        int totalPemakaian    = 0;
        double totalAdmin      = 0.0;
        double totalDenda      = 0.0;
        double totalPendapatan = 0.0;

        for (int i = 0; i < jumlahData; i++) {
            totalPemakaian  += daftarPelanggan[i]->getPemakaian();
            totalAdmin      += daftarPelanggan[i]->getAdministrasi();
            totalDenda      += daftarPelanggan[i]->getDenda();
            totalPendapatan += daftarPelanggan[i]->getTotalTagihan();
        }

        double rataPemakaian = static_cast<double>(totalPemakaian) / jumlahData;

        cout << "Jumlah Pelanggan    : " << jumlahData << " pelanggan\n"
             << "Total Pemakaian Air : " << totalPemakaian << " m3\n"
             << "Rata-rata Pemakaian : " << fixed << setprecision(2) << rataPemakaian << " m3\n"
             << "Total Administrasi  : Rp" << fixed << setprecision(0) << totalAdmin << "\n"
             << "Total Denda         : Rp" << totalDenda << "\n"
             << "Total Pendapatan    : Rp" << totalPendapatan << "\n";
    }

    // --- FITUR 8: Menentukan pemakaian tertinggi ---
    void tampilkanPemakaianTertinggi() const {
        cout << "\n--- PEMAKAIAN TERTINGGI ---\n";
        if (jumlahData == 0) {
            cout << "[Info] Data masih kosong.\n";
            return;
        }

        int idxTertinggi = 0;
        for (int i = 1; i < jumlahData; i++) {
            if (daftarPelanggan[i]->getPemakaian() > daftarPelanggan[idxTertinggi]->getPemakaian()) {
                idxTertinggi = i;
            }
        }

        cout << "Pemakaian Tertinggi : " << daftarPelanggan[idxTertinggi]->getPemakaian() << " m3\n";
        daftarPelanggan[idxTertinggi]->tampilkanDetail();
    }

    // --- INFORMASI APLIKASI ---
    void tampilkanInformasiAplikasi() const {
        cout << "\n--- INFORMASI APLIKASI ---\n"
             << "Judul         : Sistem Manajemen Tagihan Air Versi 2.0\n"
             << "Mata Kuliah   : SSI1144 Algoritma dan Pengantar Pemrograman\n"
             << "Struktur OOP  : PelangganAir -> PelangganTepatWaktu & PelangganTerlambat\n"
             << "Pengelola     : TagihanManager (Array of Objects, kapasitas " << KAPASITAS_MAKS << ")\n"
             << "Ketentuan     : 0-10 m3 @ Rp2.500 | 11-20 m3 @ Rp4.000 | >20 m3 @ Rp6.000\n"
             << "                Administrasi Rp7.500 | Denda Terlambat 5% biaya pemakaian\n";
    }
};

// ============================================================================
// BAGIAN 5: FUNGSI UTAMA (main)
// Menjalankan menu berulang hingga pengguna memilih keluar.
// ============================================================================
int main() {
    TagihanManager manager;
    int pilihan;

    do {
        cout << "\n=================================================\n"
             << "    SISTEM MANAJEMEN TAGIHAN AIR VERSI 2.0\n"
             << "=================================================\n"
             << "1. Tambahkan Pelanggan\n"
             << "2. Proses Hitung Ulang & Klasifikasi Tarif\n"
             << "3. Cari Pelanggan\n"
             << "4. Ubah Meter Akhir & Hitung Ulang\n"
             << "5. Ubah Status Pembayaran\n"
             << "6. Tampilkan Seluruh Pelanggan\n"
             << "7. Total Pemakaian & Pendapatan\n"
             << "8. Tampilkan Pemakaian Tertinggi\n"
             << "9. Informasi Aplikasi\n"
             << "0. Keluar\n"
             << "-------------------------------------------------\n";

        pilihan = bacaAngkaValid("Pilih menu (0-9): ", 0);

        switch (pilihan) {
            case 1: manager.tambahPelanggan(); break;
            case 2: manager.prosesDanHitungUlang(); break;
            case 3: manager.cariPelanggan(); break;
            case 4: manager.ubahMeterPelanggan(); break;
            case 5: manager.ubahStatusBayarPelanggan(); break;
            case 6: manager.tampilkanSeluruhPelanggan(); break;
            case 7: manager.tampilkanTotalPemakaianDanPendapatan(); break;
            case 8: manager.tampilkanPemakaianTertinggi(); break;
            case 9: manager.tampilkanInformasiAplikasi(); break;
            case 0: cout << "Keluar dari aplikasi. Terima kasih.\n"; break;
            default: cout << "[Error] Pilihan tidak tersedia. Pilih 0 sampai 9.\n"; break;
        }
    } while (pilihan != 0);

    return 0;
}