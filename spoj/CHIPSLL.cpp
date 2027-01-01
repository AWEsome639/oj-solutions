#include <cstdio>
#include <cstring>
#include <vector>
using namespace std;

static const int SZ = 2002 * 2002;
static const unsigned char BLK = 0xFF;
static unsigned char wt[SZ];
static int dst[SZ];
static vector<int> bk[64];

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    for (int tc = 1; tc <= T; ++tc) {
        int N, M, Cx, Cy, Mx, My;
        long long seed;
        scanf("%d %d %d %d %d %d", &N, &M, &Cx, &Cy, &Mx, &My);
        scanf("%lld", &seed);
        int W = M + 2;
        int ex = Cx, ey = Cy, mx = Mx, my = My;
        for (int i = 0; i <= N + 1; ++i) {
            unsigned char* row = wt + (long)i * W;
            row[0] = BLK; row[M + 1] = BLK;
            if (i == 0 || i == N + 1) { for (int j = 1; j <= M; ++j) row[j] = BLK; }
        }
        for (int i = 1; i <= N; ++i) {
            unsigned char* row = wt + (long)i * W;
            for (int j = 1; j <= M; ++j) {
                if ((i == Cx && j == Cy) || (i == Mx && j == My)) { row[j] = 1; continue; }
                seed = (seed * 1000003LL + 10007LL) % 1000000009LL;
                int power = (int)(seed % 63);
                row[j] = (unsigned char)(power == 0 ? 1 : power + 1);
            }
        }
        int s = ex * W + ey, t = mx * W + my;
        int total = (N + 2) * W;
        memset(dst, 0x3f, sizeof(int) * (size_t)total);
        for (int i = 0; i < 64; ++i) bk[i].clear();
        dst[s] = 0;
        bk[0].push_back(s);
        long long pending = 1;
        int d = 0, ans = -1;
        while (pending > 0) {
            vector<int>& b = bk[d & 63];
            if (b.empty()) { ++d; continue; }
            int u = b.back(); b.pop_back(); --pending;
            if (dst[u] != d) continue;
            if (u == t) { ans = d; break; }
            int v;
            v = u - 1;
            if (wt[v] != BLK) { int nd = d + wt[v]; if (nd < dst[v]) { dst[v] = nd; bk[nd & 63].push_back(v); ++pending; } }
            v = u + 1;
            if (wt[v] != BLK) { int nd = d + wt[v]; if (nd < dst[v]) { dst[v] = nd; bk[nd & 63].push_back(v); ++pending; } }
            v = u - W;
            if (wt[v] != BLK) { int nd = d + wt[v]; if (nd < dst[v]) { dst[v] = nd; bk[nd & 63].push_back(v); ++pending; } }
            v = u + W;
            if (wt[v] != BLK) { int nd = d + wt[v]; if (nd < dst[v]) { dst[v] = nd; bk[nd & 63].push_back(v); ++pending; } }
        }
        printf("Case %d: %d\n", tc, ans);
    }
    return 0;
}
