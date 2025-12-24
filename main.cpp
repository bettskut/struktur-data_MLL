#include <iostream>
#include "tubes.h"

using namespace std;
// elberth skabaaday mon mon
// konceters
int main() {
    ListLokasi L;
    ListTim T;
    ListRelasi R;

    createListLokasi(L);
    createListTim(T);
    createListRelasi(R);

    int pilihan;

    do {
        cout << "==============================================\n";
        cout << " SISTEM PENDATAAN LOKASI BENCANA & TIM PENANGANAN\n";
        cout << "                 MLL TIPE B\n";
        cout << "==============================================\n";
        cout << "1  . Tambah Lokasi Bencana (Parent)\n";
        cout << "2  . Tambah Tim Penanganan (Child)\n";
        cout << "3  . Tambah Relasi Penugasan Tim ke Lokasi\n";
        cout << "4  . Hapus Lokasi Bencana\n";
        cout << "5  . Hapus Tim Penanganan\n";
        cout << "6  . Hapus Relasi Penugasan\n";
        cout << "7  . Cari Lokasi Bencana\n";
        cout << "8  . Cari Tim Penanganan\n";
        cout << "9  . Cek Relasi Lokasi & Tim Tertentu\n";
        cout << "10 . Tampilkan Semua Lokasi Bencana\n";
        cout << "11 . Tampilkan Semua Tim Penanganan\n";
        cout << "12 . Tampilkan Tim dari Lokasi Tertentu\n";
        cout << "13 . Tampilkan Lokasi yang Ditangani Tim Tertentu\n";
        cout << "14 . Tampilkan Setiap Lokasi + Tim yang Menangani\n";
        cout << "15 . Tampilkan Setiap Tim + Lokasi yang Ditangani\n";
        cout << "16 . Hitung Jumlah Tim pada Satu Lokasi\n";
        cout << "17 . Hitung Jumlah Lokasi yang Ditangani Satu Tim\n";
        cout << "18 . Hitung Tim yang Belum Punya Penugasan\n";
        cout << "19 . Hitung Lokasi yang Belum Punya Tim\n";
        cout << "20 . Edit Relasi Penugasan\n";
        cout << "0  . Keluar\n";
        cout << "----------------------------------------------\n";
        cout << "Pilih menu: ";

        cin >> pilihan;

        cout << "\n";

        switch (pilihan) {
        case 1:  insertParent(L); break;
        case 2:  insertChild(T); break;
        case 3:  insertRelation(L, T, R); break;
        case 4:  deleteParent(L, R); break;
        case 5:  deleteChild(T, R); break;
        case 6:  deleteRelation(R); break;
        case 7:  findParent(L); break;
        case 8:  findChild(T); break;
        case 9:  findParentChildRelation(L, T, R); break;
        case 10: showAllParent(L); break;
        case 11: showAllChild(T); break;
        case 12: showChildFromParent(L, R); break;
        case 13: showParentFromChild(T, R); break;
        case 14: showAllParentWithChild(L, T, R); break;
        case 15: showAllChildWithParent(L, T, R); break;
        case 16: countChildOfParent(L, R); break;
        case 17: countParentOfChild(T, R); break;
        case 18: countChildWithoutParent(T, R); break;
        case 19: countParentWithoutChild(L, R); break;
        case 20: editRelation(L, T, R); break;
        case 0:
            cout << "Program selesai.\n";
            break;
        default:
            cout << "Menu tidak valid.\n";
        }

        cout << "\n";

    } while (pilihan != 0);

    return 0;
}
