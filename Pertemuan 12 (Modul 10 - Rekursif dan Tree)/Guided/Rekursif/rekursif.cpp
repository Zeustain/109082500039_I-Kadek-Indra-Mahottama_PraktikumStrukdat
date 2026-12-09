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