#include "graph.h"

void createGraph(Graph &G) {
    G.first = NULL;
}

Vertex *cariVertex(Graph G, string nama) {
    Vertex *P = G.first;
    while (P != NULL && P->nama != nama) {
        P = P->next;
    }
    return P;
}

void tambahVertex(Graph &G, string nama) {
    if (cariVertex(G, nama) != NULL) {
        cout << "Daerah sudah ada." << endl;
        return;
    }
    Vertex *baru = new Vertex;
    baru->nama = nama;
    baru->firstEdge = NULL;
    baru->next = NULL;

    if (G.first == NULL) {
        G.first = baru;
    } else {
        Vertex *P = G.first;
        while (P->next != NULL) {
            P = P->next;
        }
        P->next = baru;
    }
    cout << "Daerah " << nama << " ditambahkan." << endl;
}

void tambahEdgeSatuArah(Vertex *A, Vertex *B, int bobot) {
    Edge *baru = new Edge;
    baru->tujuan = B;
    baru->bobot = bobot;
    baru->next = A->firstEdge;
    A->firstEdge = baru;
}

void tambahEdge(Graph &G, string namaA, string namaB, int bobot) {
    Vertex *A = cariVertex(G, namaA);
    Vertex *B = cariVertex(G, namaB);

    if (A == NULL || B == NULL || A == B || bobot <= 0) {
        cout << "Data tidak valid / daerah tidak ditemukan." << endl;
        return;
    }
    tambahEdgeSatuArah(A, B, bobot);
    tambahEdgeSatuArah(B, A, bobot);
    cout << "Jalan " << namaA << " <-> " << namaB << " ditambahkan." << endl;
}

void tampilGraph(Graph G) {
    Vertex *P = G.first;
    while (P != NULL) {
        cout << P->nama << " : ";
        Edge *E = P->firstEdge;
        while (E != NULL) {
            cout << E->tujuan->nama << "(" << E->bobot << ") ";
            E = E->next;
        }
        cout << endl;
        P = P->next;
    }
}

void cariRuteTerpendek(Graph &G, string namaAsal, string namaTujuan) {
    Vertex *asal = cariVertex(G, namaAsal);
    Vertex *tujuan = cariVertex(G, namaTujuan);
    if (asal == NULL || tujuan == NULL) {
        cout << "Daerah asal atau tujuan tidak ditemukan." << endl;
        return;
    }

    for (Vertex *P = G.first; P != NULL; P = P->next) {
        P->jarak = INF;
        P->selesai = false;
        P->sebelum = NULL;
    }
    asal->jarak = 0;

    while (true) {
        Vertex *terdekat = NULL;
        for (Vertex *P = G.first; P != NULL; P = P->next) {
            if (!P->selesai && P->jarak < INF) {
                if (terdekat == NULL || P->jarak < terdekat->jarak) {
                    terdekat = P;
                }
            }
        }
        if (terdekat == NULL) {
            break;
        }
        terdekat->selesai = true;

        for (Edge *E = terdekat->firstEdge; E != NULL; E = E->next) {
            int jarakBaru = terdekat->jarak + E->bobot;
            if (jarakBaru < E->tujuan->jarak) {
                E->tujuan->jarak = jarakBaru;
                E->tujuan->sebelum = terdekat;
            }
        }
    }

    if (tujuan->jarak == INF) {
        cout << "Tidak ada rute dari " << namaAsal << " ke " << namaTujuan << "." << endl;
        return;
    }

    Vertex *rute[100];
    int jumlah = 0;
    for (Vertex *V = tujuan; V != NULL; V = V->sebelum) {
        rute[jumlah] = V;
        jumlah++;
    }

    cout << endl << "Rute terpendek:" << endl;
    for (int i = jumlah - 1; i > 0; i--) {
        cout << rute[i]->nama << " -> " << rute[i - 1]->nama
             << " = " << rute[i - 1]->jarak - rute[i]->jarak << endl;
    }
    cout << "Total jarak : " << tujuan->jarak << endl;
}