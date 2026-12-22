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