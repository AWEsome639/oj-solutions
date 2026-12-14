#include <bits/stdc++.h>
using namespace std;

const int MAXM = 1505;
bitset<MAXM> water[1505], reach[1505], nxt[1505];

int main() {
    int n, m, k;
    scanf("%d %d %d", &n, &m, &k);
    for (int i = 0; i < n; ++i) {
        char buf[1505];
        scanf("%s", buf);
        for (int j = 0; j < m; ++j)
            if (buf[j] == '0') water[i].set(j);
        reach[i] = water[i];
    }
    static char s[5000005];
    scanf("%s", s);

    for (int t = 0; t < k; ++t) {
        char c = s[t];
        for (int i = 0; i < n; ++i) nxt[i].reset();
        if (c == 'w') {
            for (int i = 0; i + 1 < n; ++i) nxt[i] = reach[i + 1];
        } else if (c == 's') {
            for (int i = 1; i < n; ++i) nxt[i] = reach[i - 1];
        } else if (c == 'a') {
            for (int i = 0; i < n; ++i) nxt[i] = reach[i] >> 1;
        } else {
            for (int i = 0; i < n; ++i) nxt[i] = reach[i] << 1;
        }
        for (int i = 0; i < n; ++i) reach[i] = nxt[i] & water[i];
    }

    long long ans = 0;
    for (int i = 0; i < n; ++i) ans += reach[i].count();
    printf("%lld\n", ans);
    return 0;
}
// Time: O(k * n * m / 64), Memory: O(n * m / 64)
