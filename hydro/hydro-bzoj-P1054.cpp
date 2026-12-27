#include <bits/stdc++.h>
using namespace std;

// 4x4 board: BFS over 2^16 bitmask states (toy moves up/down/left/right to empty cell)
int main() {
    int init = 0, tgt = 0;
    char c;
    for (int i = 0; i < 16; ++i) { if (!(cin >> c)) return 0; if (c == '1') init |= (1 << i); }
    for (int i = 0; i < 16; ++i) { cin >> c; if (c == '1') tgt |= (1 << i); }
    if (__builtin_popcount((unsigned)init) != __builtin_popcount((unsigned)tgt)) { puts("-1"); return 0; }
    vector<int> dist(1 << 16, -1);
    queue<int> q;
    dist[init] = 0; q.push(init);
    while (!q.empty()) {
        int m = q.front(); q.pop();
        if (m == tgt) { printf("%d\n", dist[m]); return 0; }
        for (int i = 0; i < 16; ++i) {
            if (!(m >> i & 1)) continue;
            int r = i / 4, cc = i % 4;
            int nb[4], cntn = 0;
            if (r > 0) nb[cntn++] = i - 4;
            if (r < 3) nb[cntn++] = i + 4;
            if (cc > 0) nb[cntn++] = i - 1;
            if (cc < 3) nb[cntn++] = i + 1;
            for (int k = 0; k < cntn; ++k) {
                int j = nb[k];
                if (!(m >> j & 1)) {
                    int nm = (m ^ (1 << i)) | (1 << j);
                    if (dist[nm] < 0) { dist[nm] = dist[m] + 1; q.push(nm); }
                }
            }
        }
    }
    puts("-1");
    return 0;
}
