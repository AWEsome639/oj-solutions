#include <bits/stdc++.h>
using namespace std;

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        int n;
        if (scanf("%d", &n) != 1) return 0;
        // xor sum of all piles
        unsigned long long x = 0;
        for (int i = 0; i < n; ++i) {
            unsigned long long a;
            if (scanf("%llu", &a) != 1) return 0;
            x ^= a;
        }
        // non-zero xor sum means the first player can win
        puts(x != 0 ? "Yes" : "No");
    }
    return 0;
}
