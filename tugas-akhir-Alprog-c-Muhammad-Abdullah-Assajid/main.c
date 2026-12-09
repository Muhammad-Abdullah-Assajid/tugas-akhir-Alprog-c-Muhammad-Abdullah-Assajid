#include <stdio.h>
#define maks 30

typedef struct {
    int sesi;
    int jam;
    int menit;
    float jarak;
    float pace;
    float detak;
} Sesi;

int bacaInt() {
    int angka;
    while (scanf("%d", &angka) !=1) {
        while (getchar() != '\n');
        printf("Input harus berupa angka! Coba lagi: ");
    }
    return angka;
}

float bacaFloat() {
    float angka;
    while (scanf("%f", &angka) !=1) {
        while (getchar() != '\n');
        printf("Input harus berupa angka! Coba lagi: ");
    }
    return angka;
}

void perSesi(Sesi tampil) {
    printf("Sesi %d: %d jam %d menit, jarak %.2f km, pace %.2f, detak jantung %.2f BPM\n",
           tampil.sesi, tampil.jam, tampil.menit, tampil.jarak, tampil.pace, tampil.detak);
}

void tampilData(Sesi data[], int jumlah) {
    for (int i=0; i<jumlah; i++) {
        perSesi(data[i]);
    }
}

void urutkan(Sesi data[], float nilai[], int jumlah) {
    Sesi dataSementara;
    float nilaiSementara;
    for (int i=0; i<jumlah-1; i++) {
        for (int j=0; j<jumlah-1-i; j++) {
            if (nilai[j]>nilai[j+1]) {
                nilaiSementara=nilai[j];
                nilai[j]=nilai[j+1];
                nilai[j+1]=nilaiSementara;
                dataSementara=data[j];
                data[j]=data[j+1];
                data[j+1]=dataSementara;
            }
        }
    }
}

void saran(int menu, float rata, int jumlah) {
    float batas1, batas2;
    int kategori, umur;

    if (menu == 3) {
        do {
            printf("Masukkan umurmu (8-100 tahun): ");
            umur = bacaInt();
            if (umur<8 || umur>100) {
                printf("Peringatan: Umur harus antara 8 sampai 100!\n");
            }
        } while (umur<8 || umur>100);
        batas1=(220-umur)*0.64;  
        batas2=(220-umur)*0.76;   
    }

    printf("\n===== SARAN =====\n");
    printf("Rata-rata dari %d sesi: %.2f\n", jumlah, rata);

    if (menu == 3) {
        if (rata<batas1) {
            kategori=1;
        } else if (rata<=batas2) {
            kategori=2;
        } else {
            kategori=3;
        }
        if (kategori == 1) {
            printf("- Detak jantung rata-rata di bawah zona sedang (kurang dari 64%% detak maksimal).\n");
        } else if (kategori == 2) {
            printf("- Detak jantung rata-rata berada di zona intensitas sedang (64-76%% detak maksimal).\n");
        } else {
            printf("- Detak jantung rata-rata di zona intensitas berat (di atas 76%% detak maksimal).\n");
        }
        printf("- Detak maksimal diperkirakan %d BPM (220 - umur). Ini hanya perkiraan.\n", 220-umur);
    } else if (menu == 1) {
        printf("- Panduan Kemenkes RI: dewasa dianjurkan 150-300 menit aktivitas aerobik intensitas sedang per minggu.\n");
    } else if (menu == 2) {
        printf("- Tidak ada standar jarak per sesi yang berlaku umum. Pakai rata-rata ini sebagai pembanding latihan berikutnya.\n");
    } else {
        printf("- Tidak ada standar pace yang berlaku umum. Pakai rata-rata ini sebagai pembanding latihan berikutnya.\n");
        printf("- Ingat: semakin kecil pace, semakin cepat larimu.\n");
    }
    printf("- Informasi ini bersifat umum dan bukan pengganti saran dokter.\n");
}

void Target(int menu, Sesi data[], float nilai[], int jumlah) {
    float target;
    int ketemu=0;
    printf("Masukkan target (durasi dalam menit/jarak/BPM = minimal, pace = maksimal): ");
    target = bacaFloat();
    printf("\nHasil pencarian:\n");
    for (int i=0; i<jumlah; i++) {
        if ((menu!=4 && nilai[i]>=target) || (menu==4 && nilai[i]<=target)) {
            perSesi(data[i]);
            ketemu=1;
        }
    }
    if (ketemu == 0) {
        printf("Tidak ada sesi yang sesuai target.\n");
    }
}

void evaluasi(int menu, Sesi data[], int jumlah) {
    float nilai[maks], urutNilai[maks], total=0, rata;
    Sesi urutData[maks];
    int cari;
    for (int i=0; i<jumlah; i++) {
        if (menu == 1) {
            nilai[i]=data[i].jam*60+data[i].menit;   
        } else if (menu == 2) {
            nilai[i]=data[i].jarak;
        } else if (menu == 3) {
            nilai[i]=data[i].detak;
        } else {
            nilai[i]=data[i].pace;
        }
        urutNilai[i]=nilai[i];   
        urutData[i]=data[i];
        total+=nilai[i];
    }
    rata=total/jumlah;
    urutkan(urutData, urutNilai, jumlah);
    printf("\n===== DATA ASLI =====\n");
    tampilData(data, jumlah);
    printf("\n===== DATA TERURUT (TERKECIL KE TERBESAR) =====\n");
    tampilData(urutData, jumlah);
    saran(menu, rata, jumlah);
    printf("\nMau cari sesi berdasarkan target? (1 = ya, 0 = tidak): ");
    cari = bacaInt();
    if (cari == 1) {
        Target(menu, data, nilai, jumlah);
    }
}

void menuEvaluasi(Sesi data[], int jumlah) {
    int menu;
    printf("\n===== EVALUASI BERDASARKAN =====\n");
    printf("1. Durasi\n2. Jarak\n3. Detak Jantung (BPM)\n4. Pace\n5. Kembali\n");
    printf("Pilih menu: ");
    menu = bacaInt();
    if (menu>=1 && menu<=4) {
        evaluasi(menu, data, jumlah);
    } else if (menu!=5) {
        printf("Peringatan: Pilih menu 1 sampai 5!\n");
    }
}

int tambahSesi(Sesi data[], int jumlah) {
    Sesi baru;
    int sisa = maks - jumlah;
    int banyakSesi;
    if (sisa<=0) {
        printf("Peringatan: Kapasitas penuh (maksimal %d sesi)!\n", maks);
        return jumlah;
    }
    do {
        printf("Jumlah Sesi Lari (1-%d): ", sisa);
        banyakSesi=bacaInt();
        if (banyakSesi<1 || banyakSesi>sisa) {
            printf("Peringatan: Jumlah sesi harus antara 1 sampai %d!\n", sisa);
        }
    } while (banyakSesi<1 || banyakSesi>sisa);
    for (int i=0; i<banyakSesi; i++) {
        baru.sesi=jumlah+1;
        printf("\n===== INPUT SESI %d =====\n", baru.sesi);
        do {
            printf("Durasi (jam): ");
            baru.jam = bacaInt();
            printf("Durasi (menit): ");
            baru.menit = bacaInt();
            if (baru.jam<0 || baru.menit<0 || baru.menit>=60 || (baru.jam == 0 && baru.menit == 0)) {
                printf("Peringatan: Durasi tidak valid (menit 0-59, durasi tidak boleh 0)!\n");
            }
        } while (baru.jam<0 || baru.menit<0 || baru.menit>=60 || (baru.jam == 0 && baru.menit == 0));
        do {
            printf("Jarak (km): ");
            baru.jarak=bacaFloat();
            if (baru.jarak<=0) {
                printf("Peringatan: Jarak harus lebih dari 0!\n");
            }
        } while (baru.jarak<=0);
        do {
            printf("Detak jantung (BPM): ");
            baru.detak=bacaFloat();
            if (baru.detak<80 || baru.detak>220) {
                printf("Peringatan: Detak jantung harus antara 80 sampai 220!\n");
            }
        } while (baru.detak<80 || baru.detak>220);
        baru.pace=(baru.jam*60.0+baru.menit)/baru.jarak;
        data[jumlah]=baru;
        jumlah++;
    }
    printf("\n%d sesi berhasil ditambahkan! Total sesi: %d\n", banyakSesi, jumlah);
    return jumlah;
}

int main() {
    Sesi data[maks];
    int jumlah=0, menu, ulang=1;
    while (ulang == 1) {
        printf("========== MENU UTAMA ==========\n");
        printf("1. Tambah sesi lari\n");
        printf("2. Tampilkan semua data\n");
        printf("3. Evaluasi (urutkan, saran, cari)\n");
        printf("4. Keluar\n");
        printf("Pilih menu: ");
        menu=bacaInt();

        switch (menu) {
            case 1:
                jumlah=tambahSesi(data, jumlah);
                break;
            case 2:
                if (jumlah == 0) {
                    printf("Belum ada data. Tambah sesi dulu lewat menu 1.\n");
                } else {
                    printf("\n===== SEMUA DATA (%d sesi) =====\n", jumlah);
                    tampilData(data, jumlah);
                }
                break;
            case 3:
                if (jumlah == 0) {
                    printf("Belum ada data. Tambah sesi dulu lewat menu 1.\n");
                } else {
                    menuEvaluasi(data, jumlah);
                }
                break;
            case 4:
                printf("Program selesai. Tetap semangat lari!\n");
                ulang = 0;
                break;
            default:
                printf("Peringatan: Pilih menu 1 sampai 4!\n");
        }
    }
    return 0;
}