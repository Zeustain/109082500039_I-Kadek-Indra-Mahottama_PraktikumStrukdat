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