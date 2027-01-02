#include <cstdio>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;

// CWB - Chipmunks with Brain
// Each row may independently be flipped (S<->H) or kept as-is.
// A candidate k x k square is feasible iff every row inside it has a
// homogeneous column block (all H or all S), so the row can be turned
// to all-H after an optional flip.

int main() {
    int R, C;
    if (scanf("%d %d", &R, &C) != 2) return 0;
    vector<string> g(R);
    char buf[64];
    for (int i = 0; i < R; ++i) {
        scanf("%s", buf);
        g[i] = buf;
    }

    int ans = 0;
    for (int r1 = 0; r1 < R; ++r1) {
        for (int c1 = 0; c1 < C; ++c1) {
            int maxK = min(R - r1, C - c1);
            for (int k = 1; k <= maxK; ++k) {
                bool ok = true;
                for (int r = r1; r < r1 + k && ok; ++r) {
                    char t = g[r][c1];
                    for (int c = c1 + 1; c < c1 + k; ++c) {
                        if (g[r][c] != t) { ok = false; break; }
                    }
                }
                if (ok) ans = max(ans, k);
            }
        }
    }

    printf("%d\n", ans * ans);
    return 0;
}
