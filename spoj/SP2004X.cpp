#include <bits/stdc++.h>
using namespace std;

int main() {
    int D;
    if (scanf("%d", &D) != 1) return 0;
    // denominations in CHF: 10,20,50,100,200 -> divided by 10: 1,2,5,10,20
    const int val[5] = {1, 2, 5, 10, 20};
    while (D--) {
        int cnt[5];
        int k;
        for (int i = 0; i < 5; i++) scanf("%d", &cnt[i]);
        scanf("%d", &k);

        if (k < 0 || k % 10 != 0) { printf("NIE\n"); continue; }
        int K = k / 10;
        if (K == 0) { printf("TAK\n"); continue; }

        bitset<10005> reach;
        reach.set(0);
        for (int i = 0; i < 5; i++) {
            int c = cnt[i];
            for (int b = 1; c > 0; b <<= 1) {
                int take = min(b, c);
                int shift = take * val[i];
                reach |= reach << shift;
                c -= take;
            }
        }
        printf(reach[K] ? "TAK\n" : "NIE\n");
    }
    return 0;
}
