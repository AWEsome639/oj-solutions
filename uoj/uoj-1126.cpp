// UOJ #1126 【CSP-S 2026】地铁
//
// 模型：只有步行时间计入答案，乘车时间不计。
//   hall(v) --w_v-- entrance(v)          （进/出站，只在首尾各一次）
//   hall(v) --t_{i,pos}-- platform(i)    （站厅 <-> 站台，双向同权）
//   platform(i) 内部任意两站互通，代价 0 （乘车免费）
// 于是 hall(v) -> hall(u) 的代价 = min_{i∋v, j∋u} ( t_{i,v} + A[i][j] + t_{j,u} )
// 其中 A[i][j] = 线路 i 站台到线路 j 站台的最短步行代价
//   A_0[i][j] = min_{v ∈ i∩j} ( t_{i,v} + t_{j,v} )，然后 Floyd 闭包。
// 每站最多 d(<=20) 条线路 ⇒ sum_v p_v^2 <= d * sum k <= 1e7；Floyd n<=500。
#include <cstdio>
#include <cstdlib>
#include <vector>
#include <algorithm>

using namespace std;

typedef long long ll;
static const ll INF = (ll)4e18;

static inline int readInt() {
    int c = getchar();
    while (c != '-' && (c < '0' || c > '9')) {
        if (c == EOF) return 0;
        c = getchar();
    }
    int sgn = 1;
    if (c == '-') { sgn = -1; c = getchar(); }
    int x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = getchar(); }
    return x * sgn;
}

static char *obuf;
static int opos = 0;
static inline void writeLL(ll x) {
    char tmp[24];
    int len = 0;
    if (x == 0) tmp[len++] = '0';
    while (x > 0) { tmp[len++] = char('0' + (int)(x % 10)); x /= 10; }
    while (len > 0) obuf[opos++] = tmp[--len];
    obuf[opos++] = '\n';
}

int main() {
    int c = readInt();
    (void)c;
    int n = readInt();
    int m = readInt();
    int d = readInt();
    int q = readInt();

    vector<ll> w((size_t)m + 1);
    for (int v = 1; v <= m; v++) w[v] = (ll)readInt();

    // inc[v] : 经过站点 v 的 (线路, 站厅->该线路站台时间)
    vector<vector<pair<int, ll> > > inc((size_t)m + 1);
    for (int i = 0; i < n; i++) {
        int k = readInt();
        for (int j = 0; j < k; j++) {
            int a = readInt();
            ll t = (ll)readInt();
            inc[a].push_back(make_pair(i, t));
        }
    }
    (void)d;

    // A[i][j] : 线路 i 站台 -> 线路 j 站台 的最短步行代价
    vector<ll> A((size_t)n * (size_t)n, INF);
    for (int i = 0; i < n; i++) A[(size_t)i * n + i] = 0;

    for (int v = 1; v <= m; v++) {
        const vector<pair<int, ll> > &L = inc[v];
        int p = (int)L.size();
        for (int x = 0; x < p; x++) {
            ll tx = L[x].second;
            ll *rowx = &A[(size_t)L[x].first * n];
            for (int y = 0; y < p; y++) {
                ll cand = tx + L[y].second;
                ll &cur = rowx[L[y].first];
                if (cand < cur) cur = cand;
            }
        }
    }

    // Floyd 闭包
    for (int k = 0; k < n; k++) {
        const ll *Ak = &A[(size_t)k * n];
        for (int i = 0; i < n; i++) {
            ll *Ai = &A[(size_t)i * n];
            ll aik = Ai[k];
            if (aik >= INF) continue;
            for (int j = 0; j < n; j++) {
                ll cand = aik + Ak[j];
                if (cand < Ai[j]) Ai[j] = cand;
            }
        }
    }

    obuf = (char *)malloc((size_t)(q + 2) * 24 + 64);
    for (int r = 0; r < q; r++) {
        int x = readInt();
        int y = readInt();
        ll best = INF;
        const vector<pair<int, ll> > &Lx = inc[x];
        const vector<pair<int, ll> > &Ly = inc[y];
        int px = (int)Lx.size();
        int py = (int)Ly.size();
        for (int a = 0; a < px; a++) {
            const ll *rowA = &A[(size_t)Lx[a].first * n];
            ll base = Lx[a].second;
            for (int b = 0; b < py; b++) {
                ll mid = rowA[Ly[b].first];
                if (mid >= INF) continue;
                ll cand = base + mid + Ly[b].second;
                if (cand < best) best = cand;
            }
        }
        writeLL(w[x] + best + w[y]);
    }
    fwrite(obuf, 1, (size_t)opos, stdout);
    free(obuf);
    return 0;
}
