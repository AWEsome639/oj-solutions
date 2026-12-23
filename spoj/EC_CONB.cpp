#include <bits/stdc++.h>
using namespace std;
int main() {
    int N;
    if (scanf("%d", &N) != 1) return 0;
    while (N--) {
        unsigned int x;
        scanf("%u", &x);
        if ((x & 1u) == 0) {
            unsigned int y = 0;
            while (x) { y = (y << 1) | (x & 1u); x >>= 1; }
            x = y;
        }
        printf("%u\n", x);
    }
    return 0;
}
