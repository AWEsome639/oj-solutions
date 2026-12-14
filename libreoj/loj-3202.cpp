#include <bits/stdc++.h>
using namespace std;

int R, C, M;
bitset<505> row[505], water[505], nxt[505];

int main() {
    scanf("%d %d %d", &R, &C, &M);
    for (int i = 1; i <= R; i++) {
        static char s[505];
        scanf("%s", s);
        for (int j = 0; j < C; j++) {
            if (s[j] == '.') { row[i].set(j); water[i].set(j); }
        }
    }
    static char sig[5005];
    scanf("%s", sig);
    for (int step = 0; step < M; step++) {
        char c = sig[step];
        for (int i = 1; i <= R; i++) nxt[i].reset();
        for (int i = 1; i <= R; i++) {
            if ((c == 'N' || c == '?') && i + 1 <= R) nxt[i] |= row[i + 1];
            if ((c == 'S' || c == '?') && i - 1 >= 1) nxt[i] |= row[i - 1];
            if (c == 'E' || c == '?') nxt[i] |= row[i] << 1;
            if (c == 'W' || c == '?') nxt[i] |= row[i] >> 1;
        }
        for (int i = 1; i <= R; i++) {
            nxt[i] &= water[i];
            row[i] = nxt[i];
        }
    }
    long long ans = 0;
    for (int i = 1; i <= R; i++) ans += (long long)row[i].count();
    printf("%lld\n", ans);
    return 0;
}
// Time: O(M * R * C / 64), Memory: O(R * C / 64)
