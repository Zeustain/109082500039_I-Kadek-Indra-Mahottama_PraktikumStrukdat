# <h1 align="center">Laporan Praktikum Modul 14 - GRAPH</h1>
<p align="center">I Kadek Indra Mahottama - 109082500039</p>

## Dasar Teori
**Graph** merupakan struktur data non-linear yang didefinisikan sebagai himpunan tidak kosong dari simpul (*node* atau *vertex*) dan garis penghubung (*edge*) [1, 2]. Contoh penerapan sederhana dari *graph* adalah pemetaan jalur antara dua lokasi seperti Tempat Kost dan Common Lab, di mana masing-masing lokasi berperan sebagai *vertex* dan jalan yang menghubungkannya berperan sebagai *edge* [1]. Berdasarkan arah keterhubungannya, *graph* dibagi menjadi dua jenis utama [1]:
1. **Graph Berarah (*Directed Graph*):** *Graph* di mana setiap *edge* memiliki arah tertentu ($A \rightarrow B$), sehingga keterhubungan dari simpul $A$ ke simpul $B$ tidak otomatis berarti simpul $B$ terhubung balik ke simpul $A$. Salah satu penerapan penting *directed graph* adalah *Topological Sort*, yakni proses mengubah keterurutan parsial (seperti prasyarat mata kuliah atau tahapan proyek) menjadi keterurutan linear [1].
2. **Graph Tidak Berarah (*Undirected Graph*):** *Graph* di mana setiap *edge* tidak memiliki arah (bersifat bolak-balik), sehingga apabila simpul $A$ dihubungkan ke simpul $B$ maka secara otomatis $B$ juga terhubung ke $A$. Dua simpul yang dihubungkan langsung oleh sebuah *edge* disebut saling bertetangga (*adjacent*), dan pada kasus tertentu *edge* juga dapat memiliki bobot (*weight*) seperti jarak atau biaya transportasi [1, 2].

Untuk mengimplementasikan keterhubungan antar simpul ke dalam program C++, *graph* dapat direpresentasikan menggunakan **Array 2 Dimensi** (*Adjacency Matrix* berukuran $n \times n$ yang bersifat statis) atau menggunakan **Multi Linked List** (*Adjacency List* yang bersifat dinamis) [1, 3]. Pada representasi *Multi Linked List* berbasis *Abstract Data Type* (ADT), *graph* terdiri atas list induk (`ElmNode`) yang menyimpan informasi simpul, status kunjungan (`visited`), penunjuk *edge* pertama (`firstEdge`), dan penunjuk simpul berikutnya (`Next`), serta list anak (`ElmEdge`) yang menyimpan alamat simpul tujuan (`Node`) dan penunjuk *edge* berikutnya (`Next`) [1].

Agar seluruh simpul di dalam *graph* dapat ditelusuri secara sistematis tanpa terjebak perulangan tak terbatas akibat adanya siklus, digunakan atribut penanda `visited` beserta dua metode penelusuran utama [1, 2]:
1. **Breadth First Search (BFS):** Metode penelusuran melebar yang mengunjungi simpul berdasarkan tingkat kedalaman (*depth*) secara berurutan dari kiri ke kanan dengan memanfaatkan struktur data bantu **Queue** (FIFO) [1, 2].
2. **Depth First Search (DFS):** Metode penelusuran mendalam yang menelusuri satu cabang hingga mencapai ujung terdalam sebelum mundur (*backtracking*) ke cabang lainnya dengan memanfaatkan struktur data bantu **Stack** (LIFO) ataupun pendekatan **rekursif** [1, 2].

## Guided 

### 1. Implementasi ADT Undirected Graph (Adjacency List, Delete Node, BFS, dan DFS)

#### File `graph.h`
```C++
#ifndef GRAPH_H
#define GRAPH_H
#include <iostream>

using namespace std;

typedef char infoGraph;
typedef struct ElmNode *adrNode;
typedef struct ElmEdge *adrEdge;

struct ElmNode
{
    infoGraph info;
    int visited;
    adrEdge firstEdge;
    adrNode Next;
};

struct ElmEdge
{
    adrNode Node;
    adrEdge Next;
};

struct Graph
{
    adrNode First;
};

void CreateGraph(Graph &G);
adrNode AlokasiNode(infoGraph data);
adrEdge AlokasiEdge(adrNode nodeTujuan);
void InsertNode(Graph &G, infoGraph data);
adrNode FindNode(Graph G, infoGraph data);
void ConnectNode(Graph &G, infoGraph info1, infoGraph info2);
void DisconnectNode(adrNode Node1, adrNode Node2);
void DeleteNode(Graph &G, infoGraph X);
void PrintInfoGraph(Graph G);
void ResetVisited(Graph &G);
void PrintBFS(Graph G, infoGraph StartInfo);
void PrintDFS(Graph G, infoGraph StartInfo);

#endif
```

#### File `graph.cpp`
```C++
#include "graph.h"
#include <iostream>
#include <queue> //library queue untuk BFS
#include <stack> //library stack untuk DFS

using namespace std;

// prosedur untuk mengeset first dari graph sebagai NULL
void CreateGraph(Graph &G)
{
    G.First = NULL;
}

// alokasi Node baru
adrNode AlokasiNode(infoGraph data)
{
    adrNode nodeBaru = new ElmNode;
    nodeBaru->info = data;
    nodeBaru->visited = 0; // isinya 0/1
    nodeBaru->firstEdge = NULL;
    nodeBaru->Next = NULL;
    return nodeBaru;
}

// alokasi Edge baru
adrEdge AlokasiEdge(adrNode nodeTujuan)
{
    adrEdge edgeBaru = new ElmEdge;
    edgeBaru->Node = nodeTujuan;
    edgeBaru->Next = NULL;
    return edgeBaru;
}

// Menambahkan Node ke dalam Graph
void InsertNode(Graph &G, infoGraph data)
{
    adrNode nodeBaru = AlokasiNode(data);
    if (G.First == NULL)
    {
        G.First = nodeBaru;
    }
    else
    {
        // konsepnya insert last
        adrNode nodeBantu = G.First;
        while (nodeBantu->Next != NULL)
        {
            nodeBantu = nodeBantu->Next;
        }
        nodeBantu->Next = nodeBaru;
    }
}

// function untuk mencari alamat Node berdasarkan infonya
adrNode FindNode(Graph G, infoGraph data)
{
    adrNode nodeBantu = G.First;
    while (nodeBantu != NULL)
    {
        if (nodeBantu->info == data)
        {
            return nodeBantu;
        }
        nodeBantu = nodeBantu->Next;
    }
    return NULL;
}

// prosedur untuk menghubungkan dua Node (Undirected Graph)
void ConnectNode(Graph &G, infoGraph info1, infoGraph info2)
{
    adrNode node1 = FindNode(G, info1);
    adrNode node2 = FindNode(G, info2);

    if (node1 != NULL && node2 != NULL)
    {
        // Hubungkan node1 ke node2
        adrEdge Edge1 = AlokasiEdge(node2);
        Edge1->Next = node1->firstEdge; // Insert First pada list edge
        node1->firstEdge = Edge1;

        // Hubungkan node2 ke node1 (Karena Undirected/Bolak-balik)
        adrEdge Edge2 = AlokasiEdge(node1);
        Edge2->Next = node2->firstEdge;
        node2->firstEdge = Edge2;
    }
    else
    {
        cout << "Node tidak ditemukan!" << endl;
    }
}

// prosedur untuk memutuskan hubungan dua node
void DisconnectNode(adrNode node1, adrNode node2)
{
    if (node1 != NULL && node2 != NULL)
    {
        adrEdge edgeBantu = node1->firstEdge;
        adrEdge PrevE = NULL;

        // Cari edge yang mengarah ke node2 di dalam list milik node1
        while (edgeBantu != NULL && edgeBantu->Node != node2)
        {
            PrevE = edgeBantu;
            edgeBantu = edgeBantu->Next;
        }

        if (edgeBantu != NULL)
        { // jika Edge ditemukan
            if (PrevE == NULL)
            {
                // Hapus edge pertama
                node1->firstEdge = edgeBantu->Next;
            }
            else
            {
                // Hapus edge di tengah/akhir
                PrevE->Next = edgeBantu->Next;
            }
            delete edgeBantu;
        }
    }
}

// prosedur untuk menghapus Node X beserta semua edge yang berhubungan dengannya
void DeleteNode(Graph &G, infoGraph X)
{
    // 1. Cari Node yang akan dihapus (nodeHapus)
    adrNode nodeHapus = FindNode(G, X);
    if (nodeHapus == NULL)
    {
        cout << "Node tidak ditemukan." << endl;
        return;
    }

    // 2. Hapus semua Edge yang MENGARAH ke nodeHapus (Incoming Edges)
    // cek setiap node di graph, apakah punya edge ke nodeHapus
    adrNode nodeLainnya = G.First;
    while (nodeLainnya != NULL)
    {
        DisconnectNode(nodeLainnya, nodeHapus); // putus hubungan nodeLainnya ke nodeHapus
        nodeLainnya = nodeLainnya->Next;
    }

    // 3. Hapus semua Edge yang KELUAR dari nodeHapus (Outgoing Edges)
    // Deallokasi list edge milik nodeHapus
    adrEdge edgeBantu = nodeHapus->firstEdge;
    while (edgeBantu != NULL)
    {
        adrEdge tempE = edgeBantu;
        edgeBantu = edgeBantu->Next;
        delete tempE;
    }
    nodeHapus->firstEdge = NULL;

    // 4. Hapus nodeHapus dari List Utama Graph
    if (G.First == nodeHapus)
    {
        // jika nodeHapus di awal
        G.First = nodeHapus->Next;
    }
    else
    {
        // jika nodeHapus di tengah/akhir
        adrNode nodeBantu = G.First;
        while (nodeBantu->Next != nodeHapus)
        {
            nodeBantu = nodeBantu->Next;
        }
        nodeBantu->Next = nodeHapus->Next;
    }

    // 5. delete nodeHapus
    delete nodeHapus;
}

// Menampilkan isi Graph (Adjacency List)
void PrintInfoGraph(Graph G)
{
    adrNode nodeBantu = G.First;
    while (nodeBantu != NULL)
    {
        cout << "Node " << nodeBantu->info << " terhubung ke: ";
        adrEdge edgeBantu = nodeBantu->firstEdge;
        while (edgeBantu != NULL)
        {
            cout << edgeBantu->Node->info << " "; // Akses info dari node tujuan
            edgeBantu = edgeBantu->Next;
        }
        cout << endl;
        nodeBantu = nodeBantu->Next;
    }
}

// Reset status visited sebelum traversal
void ResetVisited(Graph &G)
{
    adrNode nodeReset = G.First;
    while (nodeReset != NULL)
    {
        nodeReset->visited = 0;
        nodeReset = nodeReset->Next;
    }
}

// traversal Breadth First Search / BFS (Menggunakan Queue)
void PrintBFS(Graph G, infoGraph StartInfo)
{
    ResetVisited(G);
    adrNode StartNode = FindNode(G, StartInfo);

    if (StartNode == NULL)
        return;

    queue<adrNode> Qyu;

    // Enqueue start
    Qyu.push(StartNode);
    StartNode->visited = 1;

    cout << "BFS Traversal: ";
    while (!Qyu.empty())
    {
        adrNode nodeBantu = Qyu.front();
        Qyu.pop();
        cout << nodeBantu->info << " - ";

        // Cek semua tetangga atau edge nya
        adrEdge edgeBantu = nodeBantu->firstEdge;
        while (edgeBantu != NULL)
        {
            if (edgeBantu->Node->visited == 0)
            {
                edgeBantu->Node->visited = 1;
                Qyu.push(edgeBantu->Node);
            }
            edgeBantu = edgeBantu->Next;
        }
    }
    cout << endl;
}

// Traversal Depth First Search / DFS (Menggunakan Stack)
void PrintDFS(Graph G, infoGraph StartInfo)
{
    ResetVisited(G);
    adrNode StartNode = FindNode(G, StartInfo);

    if (StartNode == NULL)
        return;

    stack<adrNode> Stak;

    Stak.push(StartNode);

    cout << "DFS Traversal: ";
    while (!Stak.empty())
    {
        adrNode nodeBantu = Stak.top();
        Stak.pop();

        if (nodeBantu->visited == 0)
        {
            nodeBantu->visited = 1;
            cout << nodeBantu->info << " - ";

            // masukkan tetangga ke stack
            adrEdge edgeBantu = nodeBantu->firstEdge;
            while (edgeBantu != NULL)
            {
                if (edgeBantu->Node->visited == 0)
                {
                    Stak.push(edgeBantu->Node);
                }
                edgeBantu = edgeBantu->Next;
            }
        }
    }
    cout << endl;
}
```

#### File `main.cpp`
```C++
#include "graph.h"
#include <iostream>
#include <queue>
#include <stack>
using namespace std;

int main()
{
    Graph G;
    CreateGraph(G);

    InsertNode(G, 'A');
    InsertNode(G, 'B');
    InsertNode(G, 'C');
    InsertNode(G, 'D');
    InsertNode(G, 'E');
    InsertNode(G, 'F');

    // Hubungkan antar node
    ConnectNode(G, 'A', 'B');
    ConnectNode(G, 'A', 'D');
    ConnectNode(G, 'B', 'C');
    ConnectNode(G, 'D', 'C');
    ConnectNode(G, 'B', 'E');
    ConnectNode(G, 'C', 'E');
    ConnectNode(G, 'C', 'F');
    ConnectNode(G, 'E', 'F');

    cout << "=== REPRESENTASI ADJACENCY LIST ===" << endl;
    PrintInfoGraph(G);
    cout << endl;

    cout << "=== HASIL TRAVERSAL ==" << endl;
    PrintBFS(G, 'A');
    PrintDFS(G, 'A');
    cout << endl;

    cout << "=== HAPUS NODE E ===" << endl;
    DeleteNode(G, 'E');
    if (FindNode(G, 'E') == NULL)
    {
        cout << "Node E berhasil terhapus" << endl;
    }
    else
    {
        cout << "Node E tidak berhasil terhapus" << endl;
    }
    cout << endl;

    cout << "=== REPRESENTASI ADJACENCY LIST ===" << endl;
    PrintInfoGraph(G);
    cout << endl;

    cout << "=== HASIL TRAVERSAL ===" << endl;
    PrintBFS(G, 'A');
    PrintDFS(G, 'A');
    return 0;
}
```
Program *guided* ini mendemonstrasikan penerapan ADT *Undirected Graph* menggunakan representasi *Adjacency List* berbasis *Multi Linked List* (`graph.h`, `graph.cpp`, dan `main.cpp`). Setiap simpul bertipe `ElmNode` menyimpan data karakter (`infoGraph`), penanda `visited`, daftar ketetanggaan (`firstEdge`), serta penunjuk ke simpul berikutnya (`Next`). Proses penyambungan simpul pada `ConnectNode` secara otomatis membuat dua *edge* bolak-balik menggunakan metode *insert first*. Keunggulan implementasi *guided* ini terlihat pada prosedur `DeleteNode`, yang secara menyeluruh memutus semua *incoming edges* dari simpul lain melalui `DisconnectNode`, mendealokasi seluruh *outgoing edges* miliknya, lalu melepaskan simpul tersebut dari daftar utama *graph*. Selain itu, `PrintBFS` memanfaatkan `std::queue` dan `PrintDFS` memanfaatkan `std::stack` dengan terlebih dahulu memanggil `ResetVisited` agar penelusuran ulang setelah penghapusan simpul `'E'` tetap berjalan akurat.

## Unguided 

### 1. Buatlah ADT Graph tidak berarah di dalam file "graph.h", implementasikan pada file "graph.cpp" beserta prosedur penelusuran `PrintDFS` dan `PrintBFS` (Latihan 1, 2, dan 3), serta uji hasil implementasinya pada file "main.cpp".

##### Gambar Soal 1_1
![Screenshot Soal Unguided 1_1](https://github.com/Zeustain/109082500039_I-Kadek-Indra-Mahottama_PraktikumStrukdat/blob/main/Pertemuan%2014/Foto%20Soal/Soal%201.png?raw=true)

##### Gambar Soal 1_2
![Screenshot Soal Unguided 1_2](https://github.com/Zeustain/109082500039_I-Kadek-Indra-Mahottama_PraktikumStrukdat/blob/main/Pertemuan%2014/Foto%20Soal/graph.png?raw=true)

#### File `graph.h`
```C++
#ifndef GRAPH_H_INCLUDED
#define GRAPH_H_INCLUDED

#include <iostream>
#include <queue>

using namespace std;

typedef char infoGraph;
typedef struct ElmNode *adrNode;
typedef struct ElmEdge *adrEdge;

struct ElmNode {
    infoGraph info;
    int visited;
    adrEdge firstEdge;
    adrNode Next;
};

struct ElmEdge {
    adrNode Node;
    adrEdge Next;
};

struct Graph {
    adrNode first;
};

void CreateGraph(Graph &G);
adrNode AlokasiNode(infoGraph X);
adrEdge AlokasiEdge(adrNode N);
void InsertNode(Graph &G, infoGraph X);
adrNode FindNode(Graph G, infoGraph X);
void ConnectNode(adrNode N1, adrNode N2);
void PrintInfoGraph(Graph G);

void ResetVisited(Graph &G);
void PrintDFS(Graph G, adrNode N);
void PrintBFS(Graph G, adrNode N);

#endif
```

#### File `graph.cpp`
```C++
#include "graph.h"

void CreateGraph(Graph &G) {
    G.first = NULL;
}

adrNode AlokasiNode(infoGraph X) {
    adrNode P = new ElmNode;
    if (P != NULL) {
        P->info = X;
        P->visited = 0;
        P->firstEdge = NULL;
        P->Next = NULL;
    }
    return P;
}

adrEdge AlokasiEdge(adrNode N) {
    adrEdge E = new ElmEdge;
    if (E != NULL) {
        E->Node = N;
        E->Next = NULL;
    }
    return E;
}

void InsertNode(Graph &G, infoGraph X) {
    adrNode P = AlokasiNode(X);
    if (G.first == NULL) {
        G.first = P;
    } else {
        adrNode Q = G.first;
        while (Q->Next != NULL) {
            Q = Q->Next;
        }
        Q->Next = P;
    }
}

adrNode FindNode(Graph G, infoGraph X) {
    adrNode P = G.first;
    while (P != NULL) {
        if (P->info == X) {
            return P;
        }
        P = P->Next;
    }
    return NULL;
}

void ConnectNode(adrNode N1, adrNode N2) {
    if (N1 == NULL || N2 == NULL) {
        return;
    }

    adrEdge E1 = AlokasiEdge(N2);
    if (N1->firstEdge == NULL) {
        N1->firstEdge = E1;
    } else {
        adrEdge temp = N1->firstEdge;
        while (temp->Next != NULL) {
            temp = temp->Next;
        }
        temp->Next = E1;
    }

    adrEdge E2 = AlokasiEdge(N1);
    if (N2->firstEdge == NULL) {
        N2->firstEdge = E2;
    } else {
        adrEdge temp = N2->firstEdge;
        while (temp->Next != NULL) {
            temp = temp->Next;
        }
        temp->Next = E2;
    }
}

void PrintInfoGraph(Graph G) {
    adrNode P = G.first;
    if (P == NULL) {
        cout << "Graph kosong." << endl;
        return;
    }
    while (P != NULL) {
        cout << P->info << " : ";
        adrEdge E = P->firstEdge;
        while (E != NULL) {
            cout << E->Node->info << " ";
            E = E->Next;
        }
        cout << endl;
        P = P->Next;
    }
}

void ResetVisited(Graph &G) {
    adrNode P = G.first;
    while (P != NULL) {
        P->visited = 0;
        P = P->Next;
    }
}

void DFSRecursive(adrNode N) {
    if (N == NULL || N->visited == 1) {
        return;
    }
    N->visited = 1;
    cout << N->info << " ";

    adrEdge E = N->firstEdge;
    while (E != NULL) {
        if (E->Node->visited == 0) {
            DFSRecursive(E->Node);
        }
        E = E->Next;
    }
}

void PrintDFS(Graph G, adrNode N) {
    ResetVisited(G);
    DFSRecursive(N);
    cout << endl;
}

void PrintBFS(Graph G, adrNode N) {
    if (N == NULL) {
        return;
    }
    ResetVisited(G);
    queue<adrNode> Q;
    Q.push(N);
    N->visited = 1;

    while (!Q.empty()) {
        adrNode curr = Q.front();
        Q.pop();
        cout << curr->info << " ";

        adrEdge E = curr->firstEdge;
        while (E != NULL) {
            if (E->Node->visited == 0) {
                E->Node->visited = 1;
                Q.push(E->Node);
            }
            E = E->Next;
        }
    }
    cout << endl;
}
```

#### File `main.cpp`
```C++
#include <iostream>
#include "graph.h"

using namespace std;

int main() {
    Graph X;
    CreateGraph(X);

    InsertNode(X, 'A');
    InsertNode(X, 'B');
    InsertNode(X, 'C');
    InsertNode(X, 'D');
    InsertNode(X, 'E');
    InsertNode(X, 'F');
    InsertNode(X, 'G');
    InsertNode(X, 'H');

    adrNode A = FindNode(X, 'A');
    adrNode B = FindNode(X, 'B');
    adrNode C = FindNode(X, 'C');
    adrNode D = FindNode(X, 'D');
    adrNode E = FindNode(X, 'E');
    adrNode F = FindNode(X, 'F');
    adrNode G_node = FindNode(X, 'G');
    adrNode H = FindNode(X, 'H');

    ConnectNode(A, B);
    ConnectNode(A, C);
    ConnectNode(B, D);
    ConnectNode(B, E);
    ConnectNode(C, F);
    ConnectNode(C, G_node);
    ConnectNode(D, H);
    ConnectNode(E, H);
    ConnectNode(F, H);
    ConnectNode(G_node, H);

    cout << "=== Deskripsi Graph ===" << endl;
    PrintInfoGraph(X);

    cout << "\n=== Hasil DFS dari A ===" << endl;
    PrintDFS(X, A);

    cout << "\n=== Hasil BFS dari A ===" << endl;
    PrintBFS(X, A);

    return 0;
}
```

### Output Unguided 1, 2, 3 :

##### Output 1
![Screenshot Output Unguided 1_1](https://github.com/Zeustain/109082500039_I-Kadek-Indra-Mahottama_PraktikumStrukdat/blob/main/Pertemuan%2014/Screenshoot%20output/Output%20Akhir.png?raw=true)

Program *unguided* ini menggabungkan penyelesaian Latihan 1, 2, dan 3 ke dalam satu struktur ADT *Undirected Graph* yang terdiri dari `graph.h`, `graph.cpp`, dan `main.cpp`. Sesuai spesifikasi pada modul, prosedur `ConnectNode` menerima langsung dua *pointer* simpul (`adrNode N1, adrNode N2`) dan menyisipkan *edge* baru di akhir daftar ketetanggaan (*insert last*) pada kedua arah sehingga urutan tetangga tersimpan sesuai urutan penyambungan. Pada `main.cpp`, dibangun 8 simpul (`'A'` hingga `'H'`) beserta 10 *edge* sesuai ilustrasi *graph* pada soal, lalu dicetak menggunakan `PrintInfoGraph`.

Untuk penelusuran *graph*, prosedur `PrintDFS` menginisialisasi ulang seluruh status `visited` melalui `ResetVisited` lalu memanggil fungsi bantu `DFSRecursive` yang menelusuri cabang terdalam secara rekursif hingga menghasilkan urutan `A B D H E F C G`. Sementara itu, prosedur `PrintBFS` memanfaatkan `std::queue` untuk memproses simpul secara melebar per tingkat kedalaman dari kiri ke kanan sehingga menghasilkan urutan `A B C D E F G H`. Pemanggilan `ResetVisited` di awal kedua prosedur memastikan bahwa tanda kunjungan dari penelusuran pertama tidak memengaruhi hasil penelusuran berikutnya.

## Kesimpulan
Praktikum Modul 14 ini memberikan pemahaman komprehensif mengenai konsep dan implementasi struktur data non-linear **Graph** berbasis *pointer* menggunakan representasi *Multi Linked List* (*Adjacency List*) dalam bahasa C++. Representasi *Multi Linked List* terbukti sangat fleksibel karena memungkinkan penambahan dan penghapusan simpul (*vertex*) maupun garis penghubung (*edge*) secara dinamis tanpa dibatasi kapasitas tetap seperti pada *Adjacency Matrix*. Pada *Undirected Graph*, setiap penghubungan dua simpul harus membentuk tautan dua arah secara simetris, dan pada operasi penghapusan simpul (`DeleteNode`) seperti pada bagian *Guided*, seluruh *edge* masuk maupun keluar wajib dibersihkan terlebih dahulu agar tidak meninggalkan *dangling pointer* atau kebocoran memori.

Selain itu, implementasi algoritma penelusuran **Breadth First Search (BFS)** dan **Depth First Search (DFS)** pada bagian *Guided* maupun *Unguided* memperlihatkan perbedaan pola kunjungan yang dipengaruhi oleh struktur data bantunya. BFS memanfaatkan **Queue** (FIFO) sehingga mengunjungi simpul secara merata per tingkat kedalaman, sedangkan DFS memanfaatkan **Stack** (LIFO) ataupun mekanisme **rekursif** sehingga menelusuri satu lintasan hingga ke ujung terdalam sebelum berpindah ke cabang lain. Penggunaan atribut `visited` yang selalu di-reset sebelum setiap proses *traversal* menjadi kunci utama agar penelusuran pada *graph* yang memiliki siklus tetap berhenti secara tepat dan mengunjungi setiap simpul tepat satu kali.

## Referensi
[1] Modul Praktikum, "Modul 14: GRAPH," Modul 14 STUKDAT.pdf, 2024.
<br>[2] Triase. (2020). *Diktat Edisi Revisi : STRUKTUR DATA*. Medan: UNIVERSITAS ISLAM NEGERI SUMATERA UTARA MEDAN.
<br>[3] Indahyati, Uce., Rahmawati Yunianita. (2020). *BUKU AJAR ALGORITMA DAN PEMROGRAMAN DALAM BAHASA C++*. Sidoarjo: Umsida Press. Diakses melalui https://doi.org/10.21070/2020/978-623-6833-67-4.