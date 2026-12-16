#include <iostream>
#include "multilist.h"

using namespace std;

int main() {
    listinduk L;
    CreateList(L);

    cout << "=== INSERT INDUK ===" << endl;
    insertFirst(L, alokasi(10));
    insertLast(L, alokasi(30));
    address Pinduk = findElm(L, 10);
    insertAfter(L, alokasi(20), Pinduk);
    printInfo(L);
    cout << "Jumlah induk : " << nbList(L) << endl << endl;

    cout << "=== INSERT ANAK ===" << endl;
    address induk10 = findElm(L, 10);
    insertFirstAnak(induk10->lanak, alokasiAnak(101));
    insertLastAnak(induk10->lanak, alokasiAnak(103));
    address_anak anak101 = findElm(induk10->lanak, 101);
    insertAfterAnak(induk10->lanak, alokasiAnak(102), anak101);

    address induk20 = findElm(L, 20);
    insertLastAnak(induk20->lanak, alokasiAnak(201));
    insertLastAnak(induk20->lanak, alokasiAnak(202));

    address induk30 = findElm(L, 30);
    insertFirstAnak(induk30->lanak, alokasiAnak(301));

    printInfo(L);
    cout << endl;

    cout << "=== CEK PENCARIAN ===" << endl;
    cout << "fFindElm(induk20)     : " << fFindElm(L, induk20) << endl;
    cout << "findBefore(induk30)   : " << findBefore(L, induk30)->info << endl;
    address_anak anak102 = findElm(induk10->lanak, 102);
    cout << "fFindElmanak(102)     : " << fFindElmanak(induk10->lanak, anak102) << endl;
    cout << "findBeforeAnak(102)   : " << findBeforeAnak(induk10->lanak, 102, anak102)->info << endl << endl;

    cout << "=== DELETE ANAK (102 dari induk 10) ===" << endl;
    delPAnak(induk10->lanak, 102);
    printInfo(L);
    cout << endl;

    cout << "=== DELETE INDUK (20 beserta semua anaknya) ===" << endl;
    delP(L, 20);
    printInfo(L);
    cout << "Jumlah induk : " << nbList(L) << endl << endl;

    cout << "=== DELETE ALL ===" << endl;
    delAll(L);
    printInfo(L);
    cout << "Jumlah induk : " << nbList(L) << endl;

    return 0;
}