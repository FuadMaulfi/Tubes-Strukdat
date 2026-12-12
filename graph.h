#ifndef GRAPH_H_INCLUDED
#define GRAPH_H_INCLUDED

#include <iostream>
#include <string>
using namespace std;

const int INF = 999999;

struct Vertex;

struct Edge {
    Vertex *tujuan;
    int bobot;
    Edge *next;
};

// Vertex = daerah
struct Vertex {
    string nama;
    Edge *firstEdge;
    Vertex *next;
    int jarak;
    bool selesai;
    Vertex *sebelum;
};

struct Graph {
    Vertex *first;
};

void createGraph(Graph &G);
Vertex *cariVertex(Graph G, string nama);
void tambahVertex(Graph &G, string nama);
void tambahEdgeSatuArah(Vertex *A, Vertex *B, int bobot);
void tambahEdge(Graph &G, string namaA, string namaB, int bobot);
void tampilGraph(Graph G);
void cariRuteTerpendek(Graph &G, string namaAsal, string namaTujuan);

#endif 