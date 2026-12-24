#include <bits/stdc++.h>
using namespace std;
// COCI 2019/2020 #1 Trobojnica: rainbow triangulation of 3-colored polygon
int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    static char s[200005];
    scanf("%s", s);
    vector<int> col(n), nxt(n), prv(n), alive(n, 1), cnt(4, 0);
    int xr = 0;
    for (int i = 0; i < n; i++) { col[i] = s[i] - '0'; cnt[col[i]]++; xr ^= col[i]; }
    if (xr != 0 || cnt[1] == n || cnt[2] == n || cnt[3] == n) { puts("NE"); return 0; }
    for (int i = 0; i < n; i++) { nxt[i] = (i + 1) % n; prv[i] = (i - 1 + n) % n; }
    vector<array<int,3>> ops;
    ops.reserve(n);
    int remaining = n, start = 0;
    auto would_all_same = [&](int p, int v) -> bool {
        int a = col[p], b = col[v], c = a ^ b;
        int rem = remaining - 1;
        for (int cc = 1; cc <= 3; cc++) {
            int val = cnt[cc] - (a == cc) - (b == cc) + (c == cc);
            if (val == rem) return true;
        }
        return false;
    };
    while (remaining > 3) {
        int chosen = -1, v = start;
        for (int sc = 0; sc < remaining; sc++, v = nxt[v]) {
            int p = prv[v];
            if (col[p] == col[v]) continue;
            if (remaining > 4 && would_all_same(p, v)) continue;
            chosen = v; break;
        }
        if (chosen == -1) {
            v = start;
            for (int sc = 0; sc < remaining; sc++, v = nxt[v]) {
                int p = prv[v];
                if (col[p] != col[v]) { chosen = v; break; }
            }
        }
        if (chosen == -1) { puts("NE"); return 0; }
        v = chosen;
        int p = prv[v], q = nxt[v];
        int a = col[p], b = col[v], c = a ^ b;
        ops.push_back({p + 1, q + 1, c});
        cnt[a]--; cnt[b]--; cnt[c]++;
        col[p] = c; nxt[p] = q; prv[q] = p; alive[v] = 0;
        remaining--;
        start = q;
    }
    puts("DA");
    for (auto &o : ops) printf("%d %d %d\n", o[0], o[1], o[2]);
    return 0;
}
