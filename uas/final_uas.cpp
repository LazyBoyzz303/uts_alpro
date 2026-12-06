#include <iostream>
#include <iomanip>
#include <string>
#include <limits>

using namespace std;

class PelangganAir {
protected:
    string nomorPelanggan;
    string namaPelanggan;
    int meterAwal;
    int meterAkhir;
    int pemakaian;
    double biayaPemakaian;
    double biayaAdmin;
    double denda;
    double totalTagihan;
    string statusPembayaran;

    static constexpr double TARIF_1 = 2500.0;
    static constexpr double TARIF_2 = 4000.0;
    static constexpr double TARIF_3 = 6000.0;
    static constexpr double ADMIN_TETAP = 7500.0;

    double hitungBiayaProgresif() const {
        if (pemakaian <= 10) {
            return pemakaian * TARIF_1;
        } else if (pemakaian <= 20) {
            return (10 * TARIF_1) + ((pemakaian - 10) * TARIF_2);
        } else {
            return (10 * TARIF_1) + (10 * TARIF_2) + ((pemakaian - 20) * TARIF_3);
        }
    }

public:
    PelangganAir(string nomor, string nama, int mAwal, int mAkhir, string statusBayar = "Belum Lunas")
        : nomorPelanggan(nomor), namaPelanggan(nama), meterAwal(mAwal), meterAkhir(mAkhir),
          pemakaian(0), biayaPemakaian(0.0), biayaAdmin(ADMIN_TETAP), denda(0.0),
          totalTagihan(0.0), statusPembayaran(statusBayar) {}

    virtual ~PelangganAir() {}

    virtual void hitungTagihan() = 0;
    virtual string getKategoriPelanggan() const = 0;

    string getNomorPelanggan() const { return nomorPelanggan; }
    string getNamaPelanggan() const { return namaPelanggan; }
    int getMeterAwal() const { return meterAwal; }
    int getMeterAkhir() const { return meterAkhir; }
    int getPemakaian() const { return pemakaian; }
    double getBiayaPemakaian() const { return biayaPemakaian; }
    double getBiayaAdmin() const { return biayaAdmin; }
    double getDenda() const { return denda; }
    double getTotalTagihan() const { return totalTagihan; }
    string getStatusPembayaran() const { return statusPembayaran; }

    bool setMeterAkhir(int mAkhirBaru) {
        if (mAkhirBaru < meterAwal) {
            return false;
        }
        meterAkhir = mAkhirBaru;
        hitungTagihan();
        return true;
    }

    void setStatusPembayaran(const string& statusBaru) {
        statusPembayaran = statusBaru;
    }

    void tampilkanDetail() const {
        cout << "Nomor Pelanggan   : " << nomorPelanggan << "\n"
             << "Nama Pelanggan    : " << namaPelanggan << "\n"
             << "Kategori          : " << getKategoriPelanggan() << "\n"
             << "Meter Awal/Akhir  : " << meterAwal << " -> " << meterAkhir << " m3\n"
             << "Pemakaian         : " << pemakaian << " m3\n"
             << "Biaya Pemakaian   : Rp" << fixed << setprecision(0) << biayaPemakaian << "\n"
             << "Biaya Admin       : Rp" << biayaAdmin << "\n"
             << "Denda             : Rp" << denda << "\n"
             << "Total Tagihan     : Rp" << totalTagihan << "\n"
             << "Status Pembayaran : " << statusPembayaran << "\n";
    }
};


class PelangganTepatWaktu : public PelangganAir {
public:
    PelangganTepatWaktu(string nomor, string nama, int mAwal, int mAkhir, string statusBayar = "Belum Lunas")
        : PelangganAir(nomor, nama, mAwal, mAkhir, statusBayar) {
        hitungTagihan();
    }

    void hitungTagihan() override {
        pemakaian = meterAkhir - meterAwal;
        biayaPemakaian = hitungBiayaProgresif();
        denda = 0.0;
        totalTagihan = biayaPemakaian + biayaAdmin + denda;
    }

    string getKategoriPelanggan() const override {
        return "Tepat Waktu";
    }
};

class PelangganTerlambat : public PelangganAir {
private:
    static constexpr double PERSEN_DENDA = 0.05;

public:
    PelangganTerlambat(string nomor, string nama, int mAwal, int mAkhir, string statusBayar = "Belum Lunas")
        : PelangganAir(nomor, nama, mAwal, mAkhir, statusBayar) {
        hitungTagihan();
    }

    void hitungTagihan() override {
        pemakaian = meterAkhir - meterAwal;
        biayaPemakaian = hitungBiayaProgresif();
        denda = biayaPemakaian * PERSEN_DENDA;
        totalTagihan = biayaPemakaian + biayaAdmin + denda;
    }

    string getKategoriPelanggan() const override {
        return "Terlambat (Denda 5%)";
    }
};
int bacaIntValid(const string& prompt, int minVal) {
    int nilai;
    while (true) {
        cout << prompt;
        if (cin >> nilai && nilai >= minVal) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return nilai;
        }
        cout << "[Error] Input harus berupa bilangan bulat >= " << minVal << ".\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

string bacaStringNonKosong(const string& prompt) {
    string teks;
    while (true) {
        cout << prompt;
        getline(cin, teks);
        if (!teks.empty()) {
            return teks;
        }
        cout << "[Error] Input tidak boleh kosong.\n";
    }
};

class TagihanManager {
private:
    static const int KAPASITAS_MAKS = 50;
    PelangganAir* daftarPelanggan[KAPASITAS_MAKS];
    int jumlahData;

    int cariIndeksByNomor(const string& nomor) const {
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

    int getJumlahData() const { return jumlahData; }
    int getKapasitasMaks() const { return KAPASITAS_MAKS; }

    void tambahData() {
        cout << "\n--- TAMBAH DATA PELANGGAN AIR ---\n";
        if (jumlahData >= KAPASITAS_MAKS) {
            cout << "[Gagal] Kapasitas penyimpanan penuh (" << KAPASITAS_MAKS << " data).\n";
            return;
        }

        string nomor = bacaStringNonKosong("Nomor Pelanggan (misal P001) : ");
        if (cariIndeksByNomor(nomor) != -1) {
            cout << "[Gagal] Nomor pelanggan '" << nomor << "' sudah terdaftar (duplikat ditolak).\n";
            return;
        }

        string nama = bacaStringNonKosong("Nama Pelanggan              : ");
        int mAwal = bacaIntValid("Meter Awal (m3)             : ", 0);
        int mAkhir = bacaIntValid("Meter Akhir (m3)            : ", mAwal);

        int jenis;
        while (true) {
            jenis = bacaIntValid("Kategori (1 = Tepat Waktu, 2 = Terlambat): ", 1);
            if (jenis == 1 || jenis == 2) break;
            cout << "[Error] Pilih 1 atau 2.\n";
        }

        int opsiBayar;
        while (true) {
            opsiBayar = bacaIntValid("Status Bayar (1 = Belum Lunas, 2 = Lunas): ", 1);
            if (opsiBayar == 1 || opsiBayar == 2) break;
            cout << "[Error] Pilih 1 atau 2.\n";
        }
        string statusBayar = (opsiBayar == 2) ? "Lunas" : "Belum Lunas";

        if (jenis == 1) {
            daftarPelanggan[jumlahData] = new PelangganTepatWaktu(nomor, nama, mAwal, mAkhir, statusBayar);
        } else {
            daftarPelanggan[jumlahData] = new PelangganTerlambat(nomor, nama, mAwal, mAkhir, statusBayar);
        }

        cout << "\n[Sukses] Data berhasil ditambahkan:\n";
        daftarPelanggan[jumlahData]->tampilkanDetail();
        jumlahData++;
    }
    void tampilkanSemua() const {
        cout << "\n--- DAFTAR SELURUH PELANGGAN AIR (" << jumlahData << "/" << KAPASITAS_MAKS << ") ---\n";
        if (jumlahData == 0) {
            cout << "[Info] Data masih kosong.\n";
            return;
        }

        cout << left << setw(8) << "No.Pel"
             << setw(18) << "Nama"
             << setw(22) << "Kategori"
             << right << setw(8) << "Pakai"
             << setw(12) << "Denda"
             << setw(13) << "Total"
             << "  " << left << setw(12) << "Status" << "\n";
        cout << string(95, '-') << "\n";

        for (int i = 0; i < jumlahData; i++) {
            PelangganAir* p = daftarPelanggan[i];
            cout << left << setw(8) << p->getNomorPelanggan()
                 << setw(18) << p->getNamaPelanggan().substr(0, 17)
                 << setw(22) << p->getKategoriPelanggan()
                 << right << setw(6) << p->getPemakaian() << "m3"
                 << setw(12) << fixed << setprecision(0) << p->getDenda()
                 << setw(13) << p->getTotalTagihan()
                 << "  " << left << setw(12) << p->getStatusPembayaran() << "\n";
        }
    }

    void cariData() const {
        cout << "\n--- CARI DATA PELANGGAN ---\n";
        if (jumlahData == 0) {
            cout << "[Info] Data masih kosong.\n";
            return;
        }

        string nomor = bacaStringNonKosong("Masukkan Nomor Pelanggan: ");
        int idx = cariIndeksByNomor(nomor);
        if (idx == -1) {
            cout << "[Info] Pelanggan dengan nomor '" << nomor << "' tidak ditemukan.\n";
        } else {
            cout << "\n[Ditemukan]\n";
            daftarPelanggan[idx]->tampilkanDetail();
        }
    }

    void ubahData() {
        cout << "\n--- UBAH DATA PELANGGAN ---\n";
        if (jumlahData == 0) {
            cout << "[Info] Data masih kosong.\n";
            return;
        }

        string nomor = bacaStringNonKosong("Masukkan Nomor Pelanggan yang akan diubah: ");
        int idx = cariIndeksByNomor(nomor);
        if (idx == -1) {
            cout << "[Info] Pelanggan dengan nomor '" << nomor << "' tidak ditemukan.\n";
            return;
        }

        cout << "\nData saat ini:\n";
        daftarPelanggan[idx]->tampilkanDetail();

        cout << "\nPilihan Ubah:\n"
             << "1. Ubah Meter Akhir (dan hitung ulang tagihan)\n"
             << "2. Ubah Status Pembayaran (Lunas / Belum Lunas)\n";
        int pilih;
        while (true) {
            pilih = bacaIntValid("Pilih (1-2): ", 1);
            if (pilih == 1 || pilih == 2) break;
            cout << "[Error] Pilih 1 atau 2.\n";
        }

        if (pilih == 1) {
            int mAkhirBaru = bacaIntValid("Masukkan Meter Akhir baru: ", daftarPelanggan[idx]->getMeterAwal());
            if (daftarPelanggan[idx]->setMeterAkhir(mAkhirBaru)) {
                cout << "\n[Sukses] Meter akhir diperbarui dan tagihan dihitung ulang:\n";
                daftarPelanggan[idx]->tampilkanDetail();
            } else {
                cout << "[Gagal] Meter akhir tidak boleh lebih kecil dari meter awal.\n";
            }
        } else {
            int st;
            while (true) {
                st = bacaIntValid("Status baru (1 = Belum Lunas, 2 = Lunas): ", 1);
                if (st == 1 || st == 2) break;
                cout << "[Error] Pilih 1 atau 2.\n";
            }
            daftarPelanggan[idx]->setStatusPembayaran(st == 2 ? "Lunas" : "Belum Lunas");
            cout << "\n[Sukses] Status pembayaran diperbarui:\n";
            daftarPelanggan[idx]->tampilkanDetail();
        }
    }

    void prosesDanAnalisisData() {
        cout << "\n--- PROSES HITUNG ULANG & KLASIFIKASI PEMAKAIAN ---\n";
        if (jumlahData == 0) {
            cout << "[Info] Data masih kosong.\n";
            return;
        }

        for (int i = 0; i < jumlahData; i++) {
            daftarPelanggan[i]->hitungTagihan();
        }

        string kategori[2] = {"Tepat Waktu", "Terlambat (Denda 5%)"};
        for (int k = 0; k < 2; k++) {
            int countRendah = 0;
            int countSedang = 0;
            int countTinggi = 0;

            for (int i = 0; i < jumlahData; i++) {
                if (daftarPelanggan[i]->getKategoriPelanggan() == kategori[k]) {
                    int pakai = daftarPelanggan[i]->getPemakaian();
                    if (pakai <= 10) {
                        countRendah++;
                    } else if (pakai <= 20) {
                        countSedang++;
                    } else {
                        countTinggi++;
                    }
                }
            }

            cout << "Kategori: " << kategori[k] << "\n"
                 << "  - Hemat (<= 10 m3)   : " << countRendah << " pelanggan\n"
                 << "  - Normal (11-20 m3)  : " << countSedang << " pelanggan\n"
                 << "  - Tinggi (> 20 m3)   : " << countTinggi << " pelanggan\n";
        }
        cout << "[Sukses] Seluruh tagihan telah divalidasi dan dihitung ulang.\n";
    }

    void tampilkanRekapitulasi() const {
        cout << "\n--- REKAPITULASI TAGIHAN AIR ---\n";
        if (jumlahData == 0) {
            cout << "[Info] Data masih kosong, rekapitulasi belum tersedia.\n";
            return;
        }

        int totalPemakaian = 0;
        int jumlahTepatWaktu = 0;
        int jumlahTerlambat = 0;
        int jumlahLunas = 0;
        double totalAdmin = 0.0;
        double totalDenda = 0.0;
        double totalPendapatan = 0.0;
        int idxTertinggi = 0;

        for (int i = 0; i < jumlahData; i++) {
            PelangganAir* p = daftarPelanggan[i];
            totalPemakaian += p->getPemakaian();
            totalAdmin += p->getBiayaAdmin();
            totalDenda += p->getDenda();
            totalPendapatan += p->getTotalTagihan();

            if (p->getKategoriPelanggan() == "Tepat Waktu") {
                jumlahTepatWaktu++;
            } else {
                jumlahTerlambat++;
            }

            if (p->getStatusPembayaran() == "Lunas") {
                jumlahLunas++;
            }

            if (p->getPemakaian() > daftarPelanggan[idxTertinggi]->getPemakaian()) {
                idxTertinggi = i;
            }
        }

        double rataRataPemakaian = static_cast<double>(totalPemakaian) / jumlahData;

        cout << "Total Pelanggan        : " << jumlahData << " pelanggan\n"
             << "  - Tepat Waktu        : " << jumlahTepatWaktu << " pelanggan\n"
             << "  - Terlambat          : " << jumlahTerlambat << " pelanggan\n"
             << "Status Pembayaran      : " << jumlahLunas << " Lunas / "
             << (jumlahData - jumlahLunas) << " Belum Lunas\n"
             << "Total Pemakaian Air    : " << totalPemakaian << " m3\n"
             << "Rata-rata Pemakaian    : " << fixed << setprecision(2) << rataRataPemakaian << " m3\n"
             << "Pemakaian Tertinggi    : " << daftarPelanggan[idxTertinggi]->getPemakaian()
             << " m3 (" << daftarPelanggan[idxTertinggi]->getNomorPelanggan()
             << " - " << daftarPelanggan[idxTertinggi]->getNamaPelanggan() << ")\n"
             << "Total Biaya Admin      : Rp" << fixed << setprecision(0) << totalAdmin << "\n"
             << "Total Denda            : Rp" << totalDenda << "\n"
             << "Total Pendapatan       : Rp" << totalPendapatan << "\n";
    }

    void tampilkanInfoAplikasi() const {
        cout << "\n--- INFORMASI APLIKASI ---\n"
             << "Nama Aplikasi : Sistem Manajemen Tagihan Air Versi 2.0 (UAS)\n"
             << "Mata Kuliah   : SSI1144 Algoritma dan Pengantar Pemrograman\n"
             << "Konsep Utama  : OOP (Parent: PelangganAir; Child: PelangganTepatWaktu,\n"
             << "                PelangganTerlambat) & Array of Objects (TagihanManager)\n"
             << "Kapasitas     : Maksimal " << KAPASITAS_MAKS << " data pelanggan\n"
             << "Aturan Tarif  : 0-10 m3 @ Rp2.500 | 11-20 m3 @ Rp4.000 | >20 m3 @ Rp6.000\n"
             << "                Biaya Admin Rp7.500 | Denda Terlambat 5% biaya pemakaian\n";
    }
};

};

int main() {
    TagihanManager manager;
    int pilihan;

    do {
        cout << "\n=============================================\n"
             << "   SISTEM MANAJEMEN TAGIHAN AIR VERSI 2.0\n"
             << "=============================================\n"
             << "1. Tambahkan Data\n"
             << "2. Tampilkan Seluruh Data\n"
             << "3. Cari Data\n"
             << "4. Ubah Data\n"
             << "5. Proses atau Hitung Data\n"
             << "6. Tampilkan Rekapitulasi\n"
             << "7. Informasi Aplikasi\n"
             << "8. Keluar\n"
             << "---------------------------------------------\n";

        pilihan = bacaIntValid("Pilih menu (1-8): ", 1);

        switch (pilihan) {
            case 1: manager.tambahData(); break;
            case 2: manager.tampilkanSemua(); break;
            case 3: manager.cariData(); break;
            case 4: manager.ubahData(); break;
            case 5: manager.prosesDanAnalisisData(); break;
            case 6: manager.tampilkanRekapitulasi(); break;
            case 7: manager.tampilkanInfoAplikasi(); break;
            case 8: cout << "Terima kasih. Program selesai.\n"; break;
            default: cout << "[Error] Pilihan menu tidak tersedia. Silakan pilih 1-8.\n"; break;
        }
    } while (pilihan != 8);

    return 0;
}