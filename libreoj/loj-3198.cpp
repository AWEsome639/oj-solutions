#include <bits/stdc++.h>
using namespace std;
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        unsigned long long q;
        scanf("%llu", &q);
        if (q == 1) { puts("0"); continue; }
        unsigned long long x = 2 * q - 1;
        int len = 0;
        for (unsigned long long t = x; t; t >>= 1) len++;
        printf("%d\n", len);
        for (int i = 0; i < len; i++) {
            int bit = (int)((x >> (len - 1 - i)) & 1ULL);
            if (bit) printf("1 %d\n", i + 1);
            else printf("2 %d\n", i + 1);
        }
    }
    return 0;
}
