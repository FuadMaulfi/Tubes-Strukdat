#include "graph.h"

int main() {
    Graph G;
    createGraph(G);

    int pilihan = 0;
    string a, b;
    int bobot;

    do {
        cout << endl;
        cout << "MENU" << endl;
        cout << "1. Tambah daerah (vertex)" << endl;
        cout << "2. Tambah jalan (edge + bobot)" << endl;
        cout << "3. Tampilkan graph" << endl;
        cout << "4. Cari rute terpendek" << endl;
        cout << "0. Keluar" << endl;
        cout << "Pilihan : ";
        cin >> pilihan;

        if (pilihan == 1) {
            cout << "Nama daerah (tanpa spasi, pakai _ kalau perlu) : ";
            cin >> a;
            tambahVertex(G, a);
        } else if (pilihan == 2) {
            cout << "Daerah pertama : ";
            cin >> a;
            cout << "Daerah kedua   : ";
            cin >> b;
            cout << "Bobot (jarak)  : ";
            cin >> bobot;
            tambahEdge(G, a, b, bobot);
        } else if (pilihan == 3) {
            tampilGraph(G);
        } else if (pilihan == 4) {
            cout << "Daerah asal   : ";
            cin >> a;
            cout << "Daerah tujuan : ";
            cin >> b;
            cariRuteTerpendek(G, a, b);
        } else if (pilihan != 0) {
            cout << "Pilihan tidak valid." << endl;
        }
    } while (pilihan != 0);

    cout << "Program selesai." << endl;
    return 0;
}