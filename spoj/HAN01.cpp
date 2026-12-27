#include <bits/stdc++.h>
using namespace std;

// pos[i]: position (peg 1/2/3) of disk i (1-based, i=1 is smallest)
int pos[65];

// Recursive function to determine positions after k moves
void hanoi(int n, int from, int to, int aux, unsigned long long k) {
    if (n == 0) return;
    unsigned long long half = 1ULL << (n - 1);
    if (k < half) {
        // Disk n hasn't moved yet, still on 'from'
        pos[n] = from;
        hanoi(n - 1, from, aux, to, k);
    } else {
        // Disk n has moved to 'to'
        pos[n] = to;
        if (k == half) {
            // All smaller disks are on aux
            for (int i = n - 1; i >= 1; --i) pos[i] = aux;
        } else {
            hanoi(n - 1, aux, to, from, k - half);
        }
    }
}

int main() {
    int t;
    scanf("%d", &t);
    while (t--) {
        int n;
        unsigned long long k;
        scanf("%d %llu", &n, &k);
        // Clear pos
        memset(pos, 0, sizeof(pos));
        hanoi(n, 1, 2, 3, k);
        // For each peg, collect disks from n down to 1
        for (int peg = 1; peg <= 3; ++peg) {
            printf("%d:", peg);
            bool first = true;
            for (int i = n; i >= 1; --i) {
                if (pos[i] == peg) {
                    if (first) printf(" ");
                    else printf("|");
                    printf("%d", i);
                    first = false;
                }
            }
            printf("\n");
        }
    }
    return 0;
}
