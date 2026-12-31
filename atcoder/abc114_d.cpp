#include <bits/stdc++.h>
using namespace std;

int main() {
    int N;
    scanf("%d", &N);
    vector<int> e(N + 1, 0);
    for (int p = 2; p <= N; p++) {
        int x = p;
        for (int d = 2; d * d <= x; d++) {
            while (x % d == 0) { e[d]++; x /= d; }
        }
        if (x > 1) e[x]++;
    }
    int c2 = 0, c4 = 0, c14 = 0, c24 = 0, c74 = 0;
    for (int p = 2; p <= N; p++) {
        if (e[p] >= 2) c2++;
        if (e[p] >= 4) c4++;
        if (e[p] >= 14) c14++;
        if (e[p] >= 24) c24++;
        if (e[p] >= 74) c74++;
    }
    long long ans = 0;
    ans += c74;
    ans += (long long)c24 * (c2 - 1);
    ans += (long long)c14 * (c4 - 1);
    ans += (long long)c4 * (c4 - 1) / 2 * (c2 - 2);
    printf("%lld\n", ans);
    return 0;
}
