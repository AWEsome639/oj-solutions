#include <bits/stdc++.h>
using namespace std;
static const int INF = 1000000000;
struct SegMin {
    int N; vector<int> t;
    void init(int n, const vector<int>& arr) {
        N = 1; while (N < n) N <<= 1;
        t.assign(2 * N, INF);
        for (int i = 1; i <= n; ++i) t[N + i - 1] = arr[i];
        for (int i = N - 1; i >= 1; --i) t[i] = min(t[i << 1], t[i << 1 | 1]);
    }
    void setv(int p, int v) { int i = N + p - 1; t[i] = v; for (i >>= 1; i; i >>= 1) t[i] = min(t[i << 1], t[i << 1 | 1]); }
    int query(int l, int r) {
        if (l > r) return INF;
        int res = INF; l = N + l - 1; r = N + r - 1;
        while (l <= r) { if (l & 1) res = min(res, t[l++]); if (!(r & 1)) res = min(res, t[r--]); l >>= 1; r >>= 1; }
        return res;
    }
};
struct SegMax {
    int N; vector<int> t;
    void init(int n, const vector<int>& arr) {
        N = 1; while (N < n) N <<= 1;
        t.assign(2 * N, -1);
        for (int i = 1; i <= n; ++i) t[N + i - 1] = arr[i];
        for (int i = N - 1; i >= 1; --i) t[i] = max(t[i << 1], t[i << 1 | 1]);
    }
    void setv(int p, int v) { int i = N + p - 1; t[i] = v; for (i >>= 1; i; i >>= 1) t[i] = max(t[i << 1], t[i << 1 | 1]); }
    int query(int l, int r) {
        if (l > r) return -1;
        int res = -1; l = N + l - 1; r = N + r - 1;
        while (l <= r) { if (l & 1) res = max(res, t[l++]); if (!(r & 1)) res = max(res, t[r--]); l >>= 1; r >>= 1; }
        return res;
    }
};
int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    vector<int> a(n + 1), inv(n + 1);
    for (int i = 1; i <= n; ++i) { scanf("%d", &a[i]); inv[a[i]] = i; }
    vector<int> s(n + 1, n + 1);
    for (int j = n - 1; j >= 1; --j) s[j] = min(s[j + 1], a[j + 1]);
    vector<int> bestR(n + 1, 0);
    {
        int p = 0;
        for (int val = 1; val <= n; ++val) {
            while (p + 1 <= n && s[p + 1] < val) ++p;
            bestR[val] = p;
        }
    }
    vector<int> arrVal(n + 1), arrPos(n + 1);
    for (int i = 1; i <= n; ++i) { arrVal[i] = i; arrPos[i] = a[i]; }
    // arrVal indexed by value v: store position of v (initial inv[v])
    for (int v = 1; v <= n; ++v) arrVal[v] = inv[v];
    SegMin unvisVal; unvisVal.init(n, arrVal);
    SegMax unvisPos; unvisPos.init(n, arrPos);
    vector<int> color(n + 1, -1);
    vector<int> que; que.reserve(n);
    auto removeVertex = [&](int pos) { unvisVal.setv(a[pos], INF); unvisPos.setv(pos, -1); };
    for (int seed = 1; seed <= n; ++seed) {
        if (color[seed] != -1) continue;
        color[seed] = 0; removeVertex(seed); que.clear(); que.push_back(seed);
        for (size_t qi = 0; qi < que.size(); ++qi) {
            int x = que[qi];
            int L = s[x] + 1, R = a[x] - 1;
            if (L <= R) {
                while (true) {
                    int pos = unvisVal.query(L, R);
                    if (pos < x) { color[pos] = color[x] ^ 1; removeVertex(pos); que.push_back(pos); }
                    else break;
                }
            }
            int Ridx = bestR[a[x]];
            if (Ridx > x) {
                while (true) {
                    int vmax = unvisPos.query(x + 1, Ridx);
                    if (vmax > a[x]) {
                        int pos = inv[vmax];
                        color[pos] = color[x] ^ 1; removeVertex(pos); que.push_back(pos);
                    } else break;
                }
            }
        }
    }
    // verify proper coloring: check same-color conflicts using static segtrees per color
    for (int c = 0; c < 2; ++c) {
        vector<int> av(n + 1, INF), ap(n + 1, -1);
        for (int v = 1; v <= n; ++v) { int pos = inv[v]; if (color[pos] == c) av[v] = pos; }
        for (int i = 1; i <= n; ++i) if (color[i] == c) ap[i] = a[i];
        SegMin vmin; vmin.init(n, av);
        SegMax pmax; pmax.init(n, ap);
        for (int x = 1; x <= n; ++x) {
            if (color[x] != c) continue;
            int L = s[x] + 1, R = a[x] - 1;
            if (L <= R) {
                int pos = vmin.query(L, R);
                if (pos > 0 && pos < x) { printf("NIE\n"); return 0; }
            }
            int Ridx = bestR[a[x]];
            if (Ridx > x) {
                int vmax = pmax.query(x + 1, Ridx);
                if (vmax > a[x]) { printf("NIE\n"); return 0; }
            }
        }
    }
    printf("TAK\n");
    for (int i = 1; i <= n; ++i) printf("%d%c", color[i] + 1, i == n ? '\n' : ' ');
    return 0;
}
