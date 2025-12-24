#include <iostream>
#include "tubes.h"

using namespace std;

void createListLokasi(ListLokasi &L) {
    L.first = nullptr;
}

void createListTim(ListTim &T) {
    T.first = nullptr;
}

void createListRelasi(ListRelasi &R) {
    R.first = nullptr;
}

void insertParent(ListLokasi &L) {
    Lokasi *baru = new Lokasi;

    cout << "Masukkan ID Lokasi: ";
    cin >> baru->idLokasi;

    cout << "Masukkan Nama Lokasi: ";
    cin >> baru->namaLokasi;

    cout << "Masukkan Jenis Bencana: ";
    cin >> baru->jenisBencana;

    baru->next = L.first;
    L.first = baru;

    cout << "Lokasi berhasil ditambahkan.\n";
}

void insertChild(ListTim &T) {
    Tim *c = new Tim;

    cout << "Masukkan ID Tim     : ";
    cin >> c->idTim;

    cout << "Masukkan Nama Tim   : ";
    cin >> c->namaTim;

    cout << "Masukkan Jenis Tim  : ";
    cin >> c->jenisTim;

    c->next = T.first;
    T.first = c;

    cout << "Data tim berhasil ditambahkan!\n";
}


void insertRelation(ListLokasi &L, ListTim &T, ListRelasi &R) {
    string idLokasi, idTim, tanggal;

    cout << "Masukkan ID Lokasi     : ";
    cin >> idLokasi;

    cout << "Masukkan ID Tim        : ";
    cin >> idTim;

    cout << "Masukkan Tanggal Tugas : ";
    cin >> tanggal;

    Lokasi *p = L.first;
    while (p != nullptr && p->idLokasi != idLokasi) {
        p = p->next;
    }

    Tim *c = T.first;
    while (c != nullptr && c->idTim != idTim) {
        c = c->next;
    }

    if (p == nullptr || c == nullptr) {
        cout << "Gagal! Lokasi atau Tim tidak ditemukan.\n";
        return;
    }

    Relasi *r = new Relasi;
    r->dataLokasi = p;
    r->dataTim = c;
    r->tanggalTugas = tanggal;

    r->next = R.first;
    R.first = r;

    cout << "Relasi berhasil ditambahkan!\n";
}

void deleteParent(ListLokasi &L, ListRelasi &R) {
    if (L.first == nullptr) {
        cout << "List lokasi kosong.\n";
        return;
    }

    string id;
    cout << "Masukkan ID Lokasi yang ingin dihapus: ";
    cin >> id;

    Lokasi *target = L.first;
    Lokasi *prevP = nullptr;
    while (target != nullptr && target->idLokasi != id) {
        prevP = target;
        target = target->next;
    }

    if (target == nullptr) {
        cout << "ID Lokasi tidak ditemukan.\n";
        return;
    }

    Relasi *r = R.first;
    Relasi *prevR = nullptr;
    while (r != nullptr) {
        if (r->dataLokasi == target) {
            Relasi *toDelete = r;
            if (prevR == nullptr) {
                R.first = r->next;
                r = R.first;
            } else {
                prevR->next = r->next;
                r = prevR->next;
            }
            delete toDelete;
        } else {
            prevR = r;
            r = r->next;
        }
    }

    if (prevP == nullptr) {
        L.first = target->next;
    } else {
        prevP->next = target->next;
    }
    delete target;

    cout << "Lokasi dan semua relasi terkait berhasil dihapus.\n";
}

void deleteChild(ListTim &T, ListRelasi &R) {
    string id;

    cout << "Masukkan ID Tim yang ingin dihapus: ";
    cin >> id;

    Tim *c = T.first;
    Tim *prev = nullptr;

    while (c != nullptr && c->idTim != id) {
        prev = c;
        c = c->next;
    }

    if (c == nullptr) {
        cout << "Tim tidak ditemukan!\n";
        return;
    }

    Relasi *r = R.first;
    Relasi *rPrev = nullptr;

    while (r != nullptr) {
        if (r->dataTim == c) {
            if (rPrev == nullptr) {
                R.first = r->next;
            } else {
                rPrev->next = r->next;
            }
            Relasi *hapus = r;
            r = r->next;
            delete hapus;
        } else {
            rPrev = r;
            r = r->next;
        }
    }

    if (prev == nullptr) {
        T.first = c->next;
    } else {
        prev->next = c->next;
    }

    delete c;

    cout << "Tim berhasil dihapus!\n";
}


void deleteRelation(ListRelasi &R) {
    string idLokasi, idTim;

    cout << "Masukkan ID Lokasi relasi yang ingin dihapus: ";
    cin >> idLokasi;
    cout << "Masukkan ID Tim relasi yang ingin dihapus   : ";
    cin >> idTim;

    Relasi *curr = R.first;
    Relasi *prev = nullptr;

    while (curr != nullptr) {
        if (curr->dataLokasi->idLokasi == idLokasi &&
            curr->dataTim->idTim == idTim) {

            if (prev == nullptr) {
                R.first = curr->next;
            } else {
                prev->next = curr->next;
            }

            delete curr;
            cout << "Relasi berhasil dihapus!\n";
            return;
        }

        prev = curr;
        curr = curr->next;
    }

    cout << "Relasi tidak ditemukan!\n";
}

void findParent(ListLokasi L) {
    string id;

    cout << "Masukkan ID Lokasi: ";
    cin >> id;

    Lokasi *p = L.first;

    while (p != nullptr && p->idLokasi != id) {
        p = p->next;
    }

    if (p == nullptr) {
        cout << "Lokasi tidak ditemukan.\n";
    } else {
        cout << "=== Data Lokasi Ditemukan ===\n";
        cout << "ID Lokasi      : " << p->idLokasi << "\n";
        cout << "Nama Lokasi    : " << p->namaLokasi << "\n";
        cout << "Jenis Bencana  : " << p->jenisBencana << "\n";
    }
}

void findChild(ListTim T) {
    string id;

    cout << "Masukkan ID Tim: ";
    cin >> id;

    Tim *c = T.first;

    while (c != nullptr) {
        if (c->idTim == id) {
            cout << "\nTim ditemukan:\n";
            cout << "ID    : " << c->idTim << "\n";
            cout << "Nama  : " << c->namaTim << "\n";
            cout << "Jenis : " << c->jenisTim << "\n";
            return;
        }
        c = c->next;
    }

    cout << "Tim tidak ditemukan.\n";
}

void findParentChildRelation(ListLokasi L, ListTim T, ListRelasi R) {
    string idLokasi, idTim;

    cout << "Masukkan ID Lokasi: ";
    cin >> idLokasi;
    cout << "Masukkan ID Tim   : ";
    cin >> idTim;

    Relasi *r = R.first;

    while (r != nullptr) {
        if (r->dataLokasi->idLokasi == idLokasi &&
            r->dataTim->idTim == idTim) {
            cout << "Relasi ditemukan! Tanggal tugas: "
                 << r->tanggalTugas << "\n";
            return;
        }
        r = r->next;
    }

    cout << "Relasi TIDAK ditemukan.\n";
}

void showAllParent(ListLokasi L) {
    if (L.first == nullptr) {
        cout << "Belum ada data lokasi.\n";
        return;
    }

    Lokasi *p = L.first;

    while (p != nullptr) {
        cout << "ID: " << p->idLokasi
             << " | Lokasi: " << p->namaLokasi
             << " | Bencana: " << p->jenisBencana << "\n";

        p = p->next;
    }
}

void showAllChild(ListTim T) {
    Tim *c = T.first;

    if (c == nullptr) {
        cout << "Belum ada tim.\n";
        return;
    }

    cout << "\n=== DAFTAR TIM ===\n";
    while (c != nullptr) {
        cout << "- " << c->idTim << " | " << c->namaTim
             << " | " << c->jenisTim << "\n";
        c = c->next;
    }
}

void showChildFromParent(ListLokasi L, ListRelasi R) {
    string id;

    cout << "Masukkan ID Lokasi: ";
    cin >> id;

    Lokasi *p = L.first;

    while (p != nullptr && p->idLokasi != id) {
        p = p->next;
    }

    if (p == nullptr) {
        cout << "Lokasi tidak ditemukan.\n";
        return;
    }

    cout << "=== Daftar Tim yang Menangani Lokasi " << p->namaLokasi << " ===\n";

    Relasi *r = R.first;
    bool ada = false;

    while (r != nullptr) {
        if (r->dataLokasi == p) {
            ada = true;
            cout << "- ID Tim   : " << r->dataTim->idTim << "\n";
            cout << "  Nama Tim : " << r->dataTim->namaTim << "\n";
            cout << "  Jenis    : " << r->dataTim->jenisTim << "\n";
            cout << "  Tanggal  : " << r->tanggalTugas << "\n\n";
        }
        r = r->next;
    }

    if (!ada) {
        cout << "Tidak ada tim yang menangani lokasi ini.\n";
    }
}

void showParentFromChild(ListTim T, ListRelasi R) {
    string idTim;

    cout << "Masukkan ID Tim: ";
    cin >> idTim;

    Tim *c = T.first;
    while (c != nullptr && c->idTim != idTim) {
        c = c->next;
    }

    if (c == nullptr) {
        cout << "Tim tidak ditemukan.\n";
        return;
    }

    cout << "\nLokasi yang ditangani oleh " << c->namaTim << ":\n";

    Relasi *r = R.first;
    bool ada = false;

    while (r != nullptr) {
        if (r->dataTim == c) {
            cout << "- " << r->dataLokasi->idLokasi
                 << " | " << r->dataLokasi->namaLokasi
                 << " | Tanggal: " << r->tanggalTugas << "\n";
            ada = true;
        }
        r = r->next;
    }

    if (!ada) cout << "(Tim ini belum menangani lokasi manapun)\n";
}

void showAllParentWithChild(ListLokasi L, ListTim T, ListRelasi R) {
    if (L.first == nullptr) {
        cout << "Belum ada data lokasi.\n";
        return;
    }

    Lokasi *p = L.first;

    while (p != nullptr) {
        cout << "\nLokasi: " << p->idLokasi << " - " << p->namaLokasi
             << " (" << p->jenisBencana << ")\n";
        cout << "Tim yang menangani:\n";

        Relasi *r = R.first;
        bool ada = false;

        while (r != nullptr) {
            if (r->dataLokasi == p) {
                cout << "  - " << r->dataTim->idTim
                     << " | " << r->dataTim->namaTim
                     << " | " << r->tanggalTugas << "\n";
                ada = true;
            }
            r = r->next;
        }

        if (!ada) {
            cout << "  (Tidak ada tim)\n";
        }

        p = p->next;
    }
}

void showAllChildWithParent(ListLokasi L, ListTim T, ListRelasi R) {
    if (T.first == nullptr) {
        cout << "Belum ada data tim.\n";
        return;
    }

    Tim *c = T.first;

    while (c != nullptr) {
        cout << "\nTim: " << c->idTim << " - " << c->namaTim
             << " (" << c->jenisTim << ")\n";
        cout << "Lokasi yang ditangani:\n";

        Relasi *r = R.first;
        bool ada = false;

        while (r != nullptr) {
            if (r->dataTim == c) {
                cout << "  - " << r->dataLokasi->idLokasi
                     << " | " << r->dataLokasi->namaLokasi
                     << " | " << r->tanggalTugas << "\n";
                ada = true;
            }
            r = r->next;
        }

        if (!ada) {
            cout << "  (Tidak ada lokasi)\n";
        }

        c = c->next;
    }
}

void countChildOfParent(ListLokasi L, ListRelasi R) {
    string idLokasi;
    cout << "Masukkan ID Lokasi: ";
    cin >> idLokasi;

    Lokasi *p = L.first;
    while (p != nullptr && p->idLokasi != idLokasi) {
        p = p->next;
    }

    if (p == nullptr) {
        cout << "Lokasi tidak ditemukan.\n";
        return;
    }

    int count = 0;
    Relasi *r = R.first;

    while (r != nullptr) {
        if (r->dataLokasi == p) {
            count++;
        }
        r = r->next;
    }

    cout << "Jumlah tim yang menangani lokasi \""
         << p->namaLokasi << "\": " << count << "\n";
}


void countParentOfChild(ListTim T, ListRelasi R) {
    string idTim;
    cout << "Masukkan ID Tim: ";
    cin >> idTim;

    Tim *c = T.first;

    while (c != nullptr && c->idTim != idTim) {
        c = c->next;
    }

    if (c == nullptr) {
        cout << "Tim tidak ditemukan.\n";
        return;
    }

    int count = 0;
    Relasi *r = R.first;

    while (r != nullptr) {
        if (r->dataTim == c) count++;
        r = r->next;
    }

    cout << "Jumlah Lokasi yang ditangani: " << count << "\n";
}

void countChildWithoutParent(ListTim T, ListRelasi R) {
    Tim *c = T.first;
    int count = 0;

    while (c != nullptr) {
        bool punyaRelasi = false;
        Relasi *r = R.first;

        while (r != nullptr) {
            if (r->dataTim == c) {
                punyaRelasi = true;
                break;
            }
            r = r->next;
        }

        if (!punyaRelasi) count++;

        c = c->next;
    }

    cout << "Jumlah tim tanpa penugasan: " << count << "\n";
}

int countParentWithoutChild(ListLokasi L, ListRelasi R) {
    int count = 0;
    Lokasi *p = L.first;

    while (p != nullptr) {
        bool adaTim = false;

        Relasi *r = R.first;
        while (r != nullptr) {
            if (r->dataLokasi == p) {
                adaTim = true;
                break;
            }
            r = r->next;
        }

        if (!adaTim) count++;

        p = p->next;
    }

    cout << "Jumlah Lokasi yang belum punya Tim: " << count << "\n";
}

void editRelation(ListLokasi &L, ListTim &T, ListRelasi &R) {
    string idLokasi, idTim;

    cout << "Masukkan ID Lokasi relasi yang ingin diedit: ";
    cin >> idLokasi;
    cout << "Masukkan ID Tim relasi yang ingin diedit   : ";
    cin >> idTim;

    Relasi *r = R.first;

    while (r != nullptr) {
        if (r->dataLokasi->idLokasi == idLokasi &&
            r->dataTim->idTim == idTim) {

            cout << "\n=== Edit Relasi ===\n";
            cout << "1. Edit tanggal tugas\n";
            cout << "2. Ganti lokasi (parent)\n";
            cout << "3. Ganti tim (child)\n";
            cout << "Pilihan: ";
            int pil;
            cin >> pil;

            if (pil == 1) {
                string tanggalBaru;
                cout << "Tanggal baru: ";
                cin >> tanggalBaru;
                r->tanggalTugas = tanggalBaru;
                cout << "Tanggal berhasil diganti!\n";
            }
            else if (pil == 2) {
                string idLokasiBaru;
                cout << "ID Lokasi baru: ";
                cin >> idLokasiBaru;

                Lokasi *p = L.first;
                while (p != nullptr && p->idLokasi != idLokasiBaru) {
                    p = p->next;
                }

                if (p != nullptr) {
                    r->dataLokasi = p;
                    cout << "Lokasi berhasil diganti!\n";
                } else {
                    cout << "Lokasi baru tidak ditemukan!\n";
                }
            }
            else if (pil == 3) {
                string idTimBaru;
                cout << "ID Tim baru: ";
                cin >> idTimBaru;

                Tim *c = T.first;
                while (c != nullptr && c->idTim != idTimBaru) {
                    c = c->next;
                }

                if (c != nullptr) {
                    r->dataTim = c;
                    cout << "Tim berhasil diganti!\n";
                } else {
                    cout << "Tim baru tidak ditemukan!\n";
                }
            }
            else {
                cout << "Pilihan tidak valid!\n";
            }

            return;
        }

        r = r->next;
    }

    cout << "Relasi tidak ditemukan!\n";
}
