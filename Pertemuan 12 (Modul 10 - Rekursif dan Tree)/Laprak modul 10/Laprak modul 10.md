# <h1 align="center">Laporan Praktikum Modul 10 - TREE</h1>
<p align="center">I Kadek Indra Mahottama - 109082500039</p>

## Dasar Teori
Rekursif merupakan suatu proses pengulangan dengan cara kesamaan-diri, di mana sebuah subprogram (fungsi atau prosedur) memanggil dirinya sendiri selama kondisi pemanggilan masih terpenuhi [1, 3]. Penggunaan subprogram rekursif memberikan manfaat dalam meningkatkan *readability*, *modularity*, dan *reusability* kode, terutama untuk permasalahan yang memiliki pola penyelesaian teratur [1]. Agar proses pemanggilan tidak berlangsung tanpa henti, setiap fungsi rekursif wajib memiliki dua kriteria utama, yaitu kondisi khusus (*base case*) yang menghentikan pemanggilan diri sendiri, serta langkah pemanggilan diri (*recursive case*) dengan parameter yang mendekati kondisi berhenti [1]. Meskipun menghasilkan penulisan algoritma yang lebih ringkas, rekursif memiliki kekurangan berupa kebutuhan memori yang lebih besar untuk menyimpan *activation record* serta waktu eksekusi tambahan untuk menanganinya [1].

Berbeda dengan *linked list*, *stack*, dan *queue* yang merupakan struktur data linear, **Tree** adalah struktur data non-linear berbentuk hierarki yang digambarkan sebagai graf tak berarah terhubung dan tidak mengandung sirkuit [1, 2]. Karakteristik utama *tree* adalah hanya terdapat satu simpul tanpa pendahulu yang disebut akar (*root*), sedangkan setiap simpul lainnya tepat memiliki satu pendahulu (*parent*) [1]. Beberapa terminologi penting dalam *tree* meliputi anak (*child*), saudara kandung (*sibling*), lintasan (*path*), derajat (*degree*), daun (*leaf*, yaitu simpul tanpa anak), simpul dalam (*internal node*), serta tinggi atau kedalaman (*height*/*depth*) yang menyatakan jumlah maksimum simpul pada cabang terdalam [1, 2].

Salah satu jenis *tree* yang menjadi fokus utama adalah **Binary Search Tree (BST)**, yakni *binary tree* (setiap simpul maksimal memiliki 2 anak) yang terurut dengan ketentuan semua nilai pada *left subtree* lebih kecil dari *parent*-nya dan semua nilai pada *right subtree* lebih besar dari *parent*-nya [1, 2]. Aturan keterurutan ini mempermudah operasi penyisipan (*insert*), pencarian (*search*), penghapusan (*delete*), serta pencarian nilai minimum (*most-left*) dan maksimum (*most-right*) [1]. Untuk menelusuri seluruh simpul secara rekursif, terdapat tiga metode *traversal* standar pada *binary tree* [1]:
1. **Pre-order:** Mengunjungi *root* terlebih dahulu, dilanjutkan *left subtree*, kemudian *right subtree* ($R \rightarrow T_1 \rightarrow T_2$) [1].
2. **In-order:** Mengunjungi *left subtree*, dilanjutkan *root*, kemudian *right subtree* ($T_1 \rightarrow R \rightarrow T_2$), yang pada BST akan menghasilkan urutan data dari terkecil ke terbesar [1].
3. **Post-order:** Mengunjungi *left subtree*, dilanjutkan *right subtree*, kemudian *root* paling akhir ($T_1 \rightarrow T_2 \rightarrow R$) [1].

## Guided 

### 1. Implementasi Fungsi Rekursif (Pangkat 2)

#### File `rekursif.h`
```C++
#ifndef REKURSIF_H
#define REKURSIF_H

// Deklarasi fungsi rekursif pangkat 2.
int pangkat_2(int x);

#endif
```

#### File `rekursif.cpp`
```C++
#include "rekursif.h"

// Implemetasi fungsi rekursif pangkat 2.

int pangkat_2(int x){
    // Koondisi khusus (base case)
    if (x==0) {
        return 1;
    }
    // Pemanggilan fungsi itu sendiri (rekursive case)
    else {
        return 2* pangkat_2(x-1);
    }
}
```

#### File `main.cpp`
```C++
#include <iostream>
#include "rekursif.h"

using namespace std;

int main() {
    int x;

    cout<< "Menghitung pangkat 2 secara rekursif"<< endl;
    cout<< "Masukan nilai x:";
    cin>>x;

    if (x<0) {
        cout<< "NIlai x harus lebih besar atau sama dengan 0."<< endl;

    } else {
        cout<<"2^"<<x<<" = " << pangkat_2(x)<<endl;
    }

    return 0;
}
```
Program *guided* sesi pertama ini mendemonstrasikan penerapan konsep fungsi rekursif berbasis ADT untuk menghitung nilai $2^x$. Deklarasi prototipe `pangkat_2(int x)` ditempatkan di file `rekursif.h` dan direalisasikan pada `rekursif.cpp`. Fungsi tersebut menerapkan kondisi berhenti (*base case*) saat $x = 0$ dengan mengembalikan nilai $1$, sementara untuk nilai $x > 0$ fungsi akan memanggil dirinya sendiri (`2 * pangkat_2(x - 1)`) secara bertahap hingga mencapai kondisi dasar. Pada `main.cpp`, program dilengkapi validasi agar pengguna hanya memasukkan bilangan bulat non-negatif sebelum memanggil fungsi rekursif.

### 2. Implementasi ADT Binary Search Tree (BST)

#### File `bst.h`
```C++
#ifndef BST_H
#define BST_H
#define Nil NULL

#include <iostream>
using namespace std;

typedef struct BST *node;

struct BST
{
    int angka;
    node left, right;
};

typedef node BinTree;

bool isEmpty(BinTree tree);
void createTree(BinTree &tree);
node alokasi(int angka);
void dealokasi(node nodeHapus);

void insertNode(BinTree &tree, node nodeBaru);
void searchByData(BinTree tree, int angka);
void preOrder(BinTree tree);
void inOrder(BinTree tree);
void postOrder(BinTree tree);

bool deleteNode(BinTree &tree, int angka);
node mostRight(BinTree tree);
node mostLeft(BinTree tree);
void deleteTree(BinTree &tree);
int size(BinTree tree);
int height(BinTree tree);

#endif
```

#### File `bst.cpp`
```C++
#include "bst.h"
#include <iostream>

using namespace std;
// NOTE : parameter tree disini maksudnya merujuk ke node; baik itu node root atau node lain dari tree

bool isEmpty(BinTree tree)
{
    if (tree == Nil)
    {
        return true;
    }
    else
    {
        return false;
    }
}

void createTree(BinTree &tree)
{
    tree = Nil;
}

node alokasi(int angkaInput)
{
    node nodeBaru = new BST;
    nodeBaru->angka = angkaInput;
    nodeBaru->left = Nil;
    nodeBaru->right = Nil;
    return nodeBaru;
}

void dealokasi(node nodeHapus)
{
    delete nodeHapus;
}

void insertNode(BinTree &tree, node nodeBaru)
{
    if (tree == Nil)
    {
        tree = nodeBaru;
        cout << "Node " << nodeBaru->angka << " berhasil ditambahkan ke dalam tree!" << endl;
        return;
    }
    else if (nodeBaru->angka < tree->angka)
    {
        insertNode(tree->left, nodeBaru);
    }
    else if (nodeBaru->angka > tree->angka)
    {
        insertNode(tree->right, nodeBaru);
    }
}

void searchByData(BinTree tree, int angkaCari)
{
    if (isEmpty(tree) == true)
    {
        cout << "Tree kosong!" << endl;
    }
    else
    {
        node nodeBantu = tree;
        node parent = Nil;
        bool ketemu = false;
        while (nodeBantu != Nil)
        {
            if (angkaCari < nodeBantu->angka)
            {
                parent = nodeBantu;
                nodeBantu = nodeBantu->left;
            }
            else if (angkaCari > nodeBantu->angka)
            {
                parent = nodeBantu;
                nodeBantu = nodeBantu->right;
            }
            else if (angkaCari == nodeBantu->angka)
            {
                ketemu = true;
                break;
            }
        }
        if (ketemu == false)
        {
            cout << "Data tidak ditemukan" << endl;
        }
        else if (ketemu == true)
        {
            cout << "Data ditemukan didalam tree!" << endl;
            cout << "Data Angka : " << nodeBantu->angka << endl;

            // menampilkan parentnya & pengecekan sibling
            node sibling = Nil;
            if (parent != Nil)
            {
                cout << "Parent : " << parent->angka << endl;
                if (parent->left == nodeBantu)
                {
                    sibling = parent->right;
                }
                else if (parent->right == nodeBantu)
                {
                    sibling = parent->left;
                }
            }
            else
            {
                cout << "Parent : - (node root)" << endl;
            }

            // menampilkan siblingnya
            if (sibling != Nil)
            {
                cout << "Sibling : " << sibling->angka << endl;
            }
            else
            {
                cout << "Sibling : - " << endl;
            }

            // menampilkan childnya
            if (nodeBantu->left != Nil)
            {
                cout << "Child kiri : " << nodeBantu->left->angka << endl;
            }
            else if (nodeBantu->left == Nil)
            {
                cout << "Child kiri : -" << endl;
            }
            if (nodeBantu->right != Nil)
            {
                cout << "Child kanan : " << nodeBantu->right->angka << endl;
            }
            else if (nodeBantu->right == Nil)
            {
                cout << "Child kanan : -" << endl;
            }
        }
    }
}

void preOrder(BinTree tree)
{ // tengah - kiri - kanan atau root - child kiri - child kanan
    if (tree == Nil)
    {
        return;
    }
    cout << tree->angka << " - ";
    preOrder(tree->left);
    preOrder(tree->right);
}

void inOrder(BinTree tree)
{ // kiri - tengah - kanan atau child kiri - root - child kanan
    if (tree == Nil)
    {
        return;
    }
    inOrder(tree->left);
    cout << tree->angka << " - ";
    inOrder(tree->right);
}

void postOrder(BinTree tree)
{ // kiri - kanan - tengah atau child kiri - child kanan - root
    if (tree == Nil)
    {
        return;
    }
    postOrder(tree->left);
    postOrder(tree->right);
    cout << tree->angka << " - ";
}

bool deleteNode(BinTree &tree, int angka)
{
    if (tree == Nil)
    {
        return false; // data tidak ditemukan di subtree ini
    }
    else
    {
        if (angka < tree->angka)
        {
            return deleteNode(tree->left, angka);
        }
        else if (angka > tree->angka)
        {
            return deleteNode(tree->right, angka);
        }
        else
        {
            // jika node yang mau dihapus ditemukan
            // Case 1 : node yang mau dihapus adalah leaf
            if (tree->left == Nil && tree->right == Nil)
            {
                node tmp = tree;
                tree = Nil;
                dealokasi(tmp);
            }
            // Case 2 : node yang mau dihapus hanya punya right child
            else if (tree->left == Nil)
            {
                node tmp = tree;
                tree = tree->right;
                dealokasi(tmp);
            }
            // Case 3 : node yang mau dihapus hanya punya left child
            else if (tree->right == Nil)
            {
                node tmp = tree;
                tree = tree->left;
                dealokasi(tmp);
            }
            // Case 4 : jika node yang mau dihapus punya dua child, maka ambil mostleft dari subtree kanan untuk menggantikan node yang mau dihapus
            else
            {
                // mostleft dari subtree kanan = node successor (node penerus)
                node successor = mostLeft(tree->right);
                // salin data successor ke node saat ini
                tree->angka = successor->angka;
                // hapus successor pada subtree kanan
                return deleteNode(tree->right, successor->angka);
            }
            return true; // berhasil dihapus
        }
    }
}

node mostRight(BinTree tree)
{
    while (tree->right != Nil)
    {
        tree = tree->right;
    }
    return tree;
}

node mostLeft(BinTree tree)
{
    while (tree->left != Nil)
    {
        tree = tree->left;
    }
    return tree;
}

void deleteTree(BinTree &tree)
{
    if (tree == Nil)
    {
        return;
    }
    else
    {
        deleteTree(tree->left);
        deleteTree(tree->right);
        dealokasi(tree);
        tree = Nil;
    }
}

int size(BinTree tree)
{ // mengembalikan jumlah semua node
    if (isEmpty(tree) == true)
    {
        return 0;
    }
    else
    {
        return 1 + size(tree->left) + size(tree->right);
    }
    cout << endl;
}

int height(BinTree tree)
{ // mengembalikan jumlah level tree
    if (isEmpty(tree) == true)
    {
        return -1; // tree kosong jika height = -1
    }
    else
    {
        int hl = height(tree->left);
        int hr = height(tree->right);
        int maxHeight;
        if (hl > hr)
        {
            maxHeight = hl;
        }
        else
        {
            maxHeight = hr;
        }
        return 1 + maxHeight;
    }
    cout << endl;
}
```

#### File `main.cpp`
```C++
#include <iostream>
#include "bst.h"

using namespace std;

int main()
{
    BinTree tree;
    createTree(tree);

    int pilih, angka;

    do
    {
        cout << "========= MENU BST =========" << endl;
        cout << "1. Insert Node" << endl;
        cout << "2. Delete Node" << endl;
        cout << "3. Search Data" << endl;
        cout << "4. Tampilkan PreOrder" << endl;
        cout << "5. Tampilkan InOrder" << endl;
        cout << "6. Tampilkan PostOrder" << endl;
        cout << "7. Size Tree (jumlah node)" << endl;
        cout << "8. Height Tree (tinggi level)" << endl;
        cout << "9. Tampilkan mostright" << endl;
        cout << "10. Tampilkan mostleft" << endl;
        cout << "11. Delete Seluruh Tree" << endl;
        cout << "0. Keluar" << endl;
        cout << "pilihan anda : ";
        cin >> pilih;
        cout << endl;

        switch (pilih)
        {
        case 1:
            cout << "Masukkan angka: ";
            cin >> angka;
            insertNode(tree, alokasi(angka));
            cout << endl;
            break;

        case 2:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
            }
            else
            {
                cout << "Masukkan angka yang ingin dihapus: ";
                cin >> angka;
                if (deleteNode(tree, angka))
                {
                    cout << "Data " << angka << " berhasil dihapus!" << endl;
                }
                else
                {
                    cout << "Data " << angka << " tidak ditemukan!" << endl;
                }
            }
            cout << endl;
            break;

        case 3:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
            }
            else
            {
                cout << "Masukkan angka yang ingin dicari: ";
                cin >> angka;
                searchByData(tree, angka);
            }
            cout << endl;
            break;

        case 4:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
            }
            else
            {
                cout << "PreOrder : ";
                preOrder(tree);
                cout << endl;
            }
            cout << endl;
            break;

        case 5:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
            }
            else
            {
                cout << "InOrder : ";
                inOrder(tree);
                cout << endl;
            }
            cout << endl;
            break;

        case 6:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
            }
            else
            {
                cout << "PostOrder : ";
                postOrder(tree);
                cout << endl;
            }
            cout << endl;
            break;

        case 7:
            cout << "Size Tree = " << size(tree) << endl;
            cout << endl;
            break;

        case 8:
            cout << "Height Tree = " << height(tree) << endl;
            cout << endl;
            break;

        case 9:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
                cout << endl;
            }
            else
            {
                cout << "Mostright : " << mostRight(tree)->angka << endl;
                cout << endl;
            }
            break;

        case 10:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
                cout << endl;
            }
            else
            {
                cout << "Mostleft : " << mostLeft(tree)->angka << endl;
                cout << endl;
            }
            break;

        case 11:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
            }
            else
            {
                deleteTree(tree);
                cout << "Seluruh tree berhasil dihapus!" << endl;
            }
            cout << endl;
            break;

        case 0:
            cout << "Keluar dari program..." << endl;
            break;

        default:
            cout << "Pilihan tidak valid!" << endl;
            break;
        }

    } while (pilih != 0);

    return 0;
}
```
Program *guided* sesi kedua ini mengimplementasikan ADT *Binary Search Tree* secara lengkap melalui `bst.h`, `bst.cpp`, dan antarmuka menu interaktif `main.cpp`. Struktur simpul `BST` menyimpan nilai integer beserta dua *pointer* anak (`left` dan `right`). Selain operasi penyisipan rekursif (`insertNode`), ketiga jenis *traversal* (`preOrder`, `inOrder`, `postOrder`), serta perhitungan `size` dan `height`, program ini menyediakan fitur `searchByData` yang menampilkan relasi lengkap simpul (parent, sibling, child kiri, dan child kanan), pencarian `mostLeft` serta `mostRight`, penghapusan seluruh pohon (`deleteTree`), hingga `deleteNode` yang menangani empat kasus penghapusan termasuk penggantian dengan *successor* (*most-left* dari *right subtree*) saat simpul memiliki dua anak.

## Unguided 

### 1. Buatlah ADT Binary Search Tree menggunakan Linked list di dalam file "bstree.h", implementasikan pada file "bstree.cpp", dan uji hasil implementasinya pada file "no1.cpp".

##### Gambar Soal 1_1
![Screenshot Soal Unguided 1_1](https://github.com/Zeustain/109082500039_I-Kadek-Indra-Mahottama_PraktikumStrukdat/blob/main/Pertemuan%2012%20(Modul%2010%20-%20Rekursif%20dan%20Tree)/Screenshoot%20untuk%20soal/soal%201.1.png?raw=true)

##### Gambar Soal 1_2
![Screenshot Soal Unguided 1_2](https://github.com/Zeustain/109082500039_I-Kadek-Indra-Mahottama_PraktikumStrukdat/blob/main/Pertemuan%2012%20(Modul%2010%20-%20Rekursif%20dan%20Tree)/Screenshoot%20untuk%20soal/soal%201.2.png?raw=true)

#### File `bstree.h`
```C++
#ifndef BSTREE_H_INCLUDED
#define BSTREE_H_INCLUDED
#include <iostream>

#define Nil NULL

using namespace std;

typedef int infotype;
typedef struct Node *address;

struct Node {
    infotype info;
    address left;
    address right;
};

address alokasi(infotype x);
void insertNode(address &root, infotype x);
address findNode(infotype x, address root);
void printInorder(address root);

int hitungJumlahNode(address root);
int hitungTotalInfo(address root, int start = 0);
int hitungKedalaman(address root, int start);

void printPreorder(address root);
void printPostorder(address root);

#endif
```

#### File `bstree.cpp`
```C++
#include "bstree.h"

address alokasi(infotype x) {
    address P;
    P = new Node;
    if (P != Nil) {
        P->info = x;
        P->left = Nil;
        P->right = Nil;
    }
    return P;
}

void insertNode(address &root, infotype x) {
    if (root == Nil) {
        root = alokasi(x);
    } else if (x < root->info) {
        insertNode(root->left, x);
    } else if (x > root->info) {
        insertNode(root->right, x);
    }
}

address findNode(infotype x, address root) {
    if (root == Nil || root->info == x) {
        return root;
    } else if (x < root->info) {
        return findNode(x, root->left);
    } else {
        return findNode(x, root->right);
    }
}

void printInorder(address root) {
    if (root != Nil) {
        printInorder(root->left);
        cout << root->info << "-";
        printInorder(root->right);
    }
}

int hitungJumlahNode(address root) {
    if (root == Nil) {
        return 0;
    }
    return 1 + hitungJumlahNode(root->left) + hitungJumlahNode(root->right);
}

int hitungTotalInfo(address root, int start) {
    if (root == Nil) {
        return 0;
    }
    return start + root->info + hitungTotalInfo(root->left, 0) + hitungTotalInfo(root->right, 0);
}

int hitungKedalaman(address root, int start) {
    int kiri, kanan;
    if (root == Nil) {
        return start;
    }
    kiri = hitungKedalaman(root->left, start + 1);
    kanan = hitungKedalaman(root->right, start + 1);
    if (kiri > kanan) {
        return kiri;
    } else {
        return kanan;
    }
}

void printPreorder(address root) {
    if (root != Nil) {
        cout << root->info << "-";
        printPreorder(root->left);
        printPreorder(root->right);
    }
}

void printPostorder(address root) {
    if (root != Nil) {
        printPostorder(root->left);
        printPostorder(root->right);
        cout << root->info << "-";
    }
}
```

#### File `no1.cpp`
```C++
#include <iostream>
#include "bstree.h"

using namespace std;

int main() {
    address root;

    cout << "Hello world!" << endl;
    root = Nil;

    insertNode(root, 1);
    insertNode(root, 2);
    insertNode(root, 4);
    insertNode(root, 6);
    insertNode(root, 5);
    insertNode(root, 3);
    insertNode(root, 6);
    insertNode(root, 7);

    printInorder(root);
    cout << endl;

    return 0;
}
```

### Output Unguided 1 :

##### Output 1
![Screenshot Output Unguided 1_1](https://github.com/Zeustain/109082500039_I-Kadek-Indra-Mahottama_PraktikumStrukdat/blob/main/Pertemuan%2012%20(Modul%2010%20-%20Rekursif%20dan%20Tree)/Screenshoot%20output/Soal%201.png?raw=true)

Program ini mengimplementasikan dasar ADT *Binary Search Tree* menggunakan representasi *linked list* pada `bstree.h` dan `bstree.cpp`, kemudian diuji melalui file `no1.cpp`. Struktur `Node` menampung data bertipe `infotype` (integer) serta *pointer* `left` dan `right`. Pada prosedur `insertNode`, penempatan simpul baru dilakukan secara rekursif mengikuti aturan BST, di mana nilai yang lebih kecil diarahkan ke `root->left` dan nilai yang lebih besar ke `root->right`. Nilai duplikat (angka `6` yang disisipkan dua kali) secara otomatis diabaikan sehingga tidak ada data ganda di dalam *tree*. Pemanggilan `printInorder(root)` menelusuri cabang kiri, mencetak simpul, lalu mengunjungi cabang kanan, sehingga menghasilkan deretan angka terurut `1-2-3-4-5-6-7-`.

### 2. Buatlah fungsi untuk menghitung jumlah node (`hitungJumlahNode`), total info seluruh node (`hitungTotalInfo`), serta kedalaman maksimal binary tree (`hitungKedalaman`) dan uji pada file "no2.cpp".

##### Gambar Soal 2_1
![Screenshot Soal Unguided 2_1](https://github.com/Zeustain/109082500039_I-Kadek-Indra-Mahottama_PraktikumStrukdat/blob/main/Pertemuan%2012%20(Modul%2010%20-%20Rekursif%20dan%20Tree)/Screenshoot%20untuk%20soal/soal%202.png?raw=true)

*File `bstree.h` dan `bstree.cpp` menggunakan code yang sama dengan Unguided 1*

#### File `no2.cpp`
```C++
#include <iostream>
#include "bstree.h"

using namespace std;

int main() {
    address root;

    cout << "Hello world!" << endl;
    root = Nil;

    insertNode(root, 1);
    insertNode(root, 2);
    insertNode(root, 6);
    insertNode(root, 4);
    insertNode(root, 5);
    insertNode(root, 3);
    insertNode(root, 6);
    insertNode(root, 7);

    printInorder(root);
    cout << "\n";
    cout << "kedalaman : " << hitungKedalaman(root, 0) << endl;
    cout << "jumlah Node : " << hitungJumlahNode(root) << endl;
    cout << "total : " << hitungTotalInfo(root, 0) << endl;

    return 0;
}
```

### Output Unguided 2 :

##### Output 1
![Screenshot Output Unguided 2_1](https://github.com/Zeustain/109082500039_I-Kadek-Indra-Mahottama_PraktikumStrukdat/blob/main/Pertemuan%2012%20(Modul%2010%20-%20Rekursif%20dan%20Tree)/Screenshoot%20output/Soal%202.png?raw=true)

File `no2.cpp` menguji tiga fungsi rekursif tambahan yang didefinisikan pada `bstree.cpp` terhadap pohon yang dibentuk dari urutan masukan `1, 2, 6, 4, 5, 3, 6, 7`. Fungsi `hitungJumlahNode` menghitung total simpul secara rekursif dengan menjumlahkan `1` untuk setiap simpul non-`Nil` beserta hasil rekursi cabang kiri dan kanannya, menghasilkan nilai `7`. Fungsi `hitungTotalInfo` mengakumulasi seluruh nilai `info` pada setiap simpul hingga menghasilkan total `28`. Sementara itu, fungsi `hitungKedalaman` menelusuri cabang kiri dan kanan sembari menambah parameter `start + 1` di setiap tingkat dan mengembalikan cabang dengan nilai maksimum, sehingga kedalaman maksimal yang tercatat adalah `5`.

### 3. Print tree secara pre-order dan post-order pada file "no3.cpp".

##### Gambar Soal 3_1
![Screenshot Soal Unguided 3_1](https://github.com/Zeustain/109082500039_I-Kadek-Indra-Mahottama_PraktikumStrukdat/blob/main/Pertemuan%2012%20(Modul%2010%20-%20Rekursif%20dan%20Tree)/Screenshoot%20untuk%20soal/soal%203.png?raw=true)

*File `bstree.h` dan `bstree.cpp` menggunakan code yang sama dengan Unguided 1*

#### File `no3.cpp`
```C++
#include <iostream>
#include "bstree.h"

using namespace std;

int main() {
    address root;

    cout << "Hello world!" << endl;
    root = Nil;

    insertNode(root, 6);
    insertNode(root, 4);
    insertNode(root, 7);
    insertNode(root, 2);
    insertNode(root, 5);
    insertNode(root, 1);
    insertNode(root, 3);

    cout << "Pre-order  : ";
    printPreorder(root);
    cout << endl;

    cout << "Post-order : ";
    printPostorder(root);
    cout << endl;

    return 0;
}
```

### Output Unguided 3 :

##### Output 1
![Screenshot Output Unguided 3_1](https://github.com/Zeustain/109082500039_I-Kadek-Indra-Mahottama_PraktikumStrukdat/blob/main/Pertemuan%2012%20(Modul%2010%20-%20Rekursif%20dan%20Tree)/Screenshoot%20output/Soal%203.png?raw=true)

File `no3.cpp` mendemonstrasikan metode *traversal* *Pre-order* dan *Post-order* menggunakan prosedur `printPreorder` dan `printPostorder` yang terdapat di `bstree.cpp`. Pohon dibangun dengan urutan penyisipan `6, 4, 7, 2, 5, 1, 3` sehingga simpul `6` menempati posisi *root*, diikuti `4` di kiri dan `7` di kanan sesuai struktur ilustrasi soal. Saat `printPreorder` dieksekusi (akar $\rightarrow$ kiri $\rightarrow$ kanan), program mencetak `6-4-2-1-3-5-7-`. Sebaliknya, saat `printPostorder` dijalankan (kiri $\rightarrow$ kanan $\rightarrow$ akar), seluruh simpul anak dicetak terlebih dahulu sebelum induknya sehingga menghasilkan `1-3-2-5-4-7-6-`.

## Kesimpulan
Praktikum Modul 10 ini memberikan pemahaman mendalam mengenai sinergi antara konsep fungsi rekursif dan struktur data non-linear **Binary Search Tree (BST)** dalam bahasa C++. Melalui sesi *Guided* pertama, terbukti bahwa fungsi rekursif mampu menyederhanakan penulisan algoritma berpola selama kondisi berhenti (*base case*) dan langkah pemanggilan dirinya (*recursive case*) didefinisikan dengan tepat. Konsep rekursif tersebut kemudian menjadi fondasi utama dalam mengelola struktur *tree* pada sesi *Guided* kedua dan seluruh bagian *Unguided*.

Implementasi ADT *Binary Search Tree* menunjukkan bahwa aturan pemisahan nilai lebih kecil di *left subtree* dan nilai lebih besar di *right subtree* memungkinkan proses penyisipan, pencarian, penghapusan, perhitungan jumlah simpul, akumulasi total nilai, hingga pengukuran kedalaman pohon berjalan secara sistematis. Selain itu, penerapan tiga metode *traversal* (*Pre-order*, *In-order*, dan *Post-order*) memperlihatkan bagaimana perubahan urutan kunjungan simpul menghasilkan keluaran yang berbeda sesuai kebutuhan, termasuk kemampuan *In-order* dalam menyajikan data BST secara otomatis terurut menaik. Pemisahan kode menggunakan ADT (`bstree.h` dan `bstree.cpp`) juga memudahkan pembuatan tiga file eksekusi mandiri (`no1.cpp`, `no2.cpp`, dan `no3.cpp`) di dalam satu folder yang sama.

## Referensi
[1] Modul Praktikum, "Modul 10: TREE (BAGIAN PERTAMA)," Modul 10 STUKDAT.pdf, 2024.
<br>[2] Triase. (2020). *Diktat Edisi Revisi : STRUKTUR DATA*. Medan: UNIVERSITAS ISLAM NEGERI SUMATERA UTARA MEDAN. 
<br>[3] Indahyati, Uce., Rahmawati Yunianita. (2020). *BUKU AJAR ALGORITMA DAN PEMROGRAMAN DALAM BAHASA C++*. Sidoarjo: Umsida Press. Diakses melalui https://doi.org/10.21070/2020/978-623-6833-67-4.