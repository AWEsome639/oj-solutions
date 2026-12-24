#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
struct Fenwick {
    int n;
    vector<int> bit;
    void init(int n_) { n = n_; bit.assign(n + 1, 0); }
    void add(int idx, int val) { for (; idx <= n; idx += idx & -idx) bit[idx] += val; }
    int sumPrefix(int idx) const { int s = 0; for (; idx > 0; idx -= idx & -idx) s += bit[idx]; return s; }
};
static inline ll C2(ll x) { return x >= 2 ? x * (x - 1) / 2 : 0; }
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        int N;
        scanf("%d", &N);
        vector<int> xs(N), ys(N);
        for (int i = 0; i < N; ++i) scanf("%d %d", &xs[i], &ys[i]);
        vector<int> comp = ys;
        sort(comp.begin(), comp.end());
        comp.erase(unique(comp.begin(), comp.end()), comp.end());
        int M = comp.size();
        vector<int> yrank(N);
        for (int i = 0; i < N; ++i)
            yrank[i] = (int)(lower_bound(comp.begin(), comp.end(), ys[i]) - comp.begin()) + 1;
        vector<int> idx(N);
        iota(idx.begin(), idx.end(), 0);
        vector<int> Lx(N), Rx(N), Ly(N), Ry(N);
        sort(idx.begin(), idx.end(), [&](int a, int b) { if (xs[a] != xs[b]) return xs[a] < xs[b]; return a < b; });
        for (int l = 0; l < N; ) {
            int r = l;
            while (r < N && xs[idx[r]] == xs[idx[l]]) ++r;
            for (int q = l; q < r; ++q) { Lx[idx[q]] = l; Rx[idx[q]] = N - r; }
            l = r;
        }
        sort(idx.begin(), idx.end(), [&](int a, int b) { if (ys[a] != ys[b]) return ys[a] < ys[b]; return a < b; });
        for (int l = 0; l < N; ) {
            int r = l;
            while (r < N && ys[idx[r]] == ys[idx[l]]) ++r;
            for (int q = l; q < r; ++q) { Ly[idx[q]] = l; Ry[idx[q]] = N - r; }
            l = r;
        }
        vector<int> SW(N, 0), NW(N, 0), SE(N, 0), NE(N, 0);
        Fenwick fw; fw.init(M);
        sort(idx.begin(), idx.end(), [&](int a, int b) { if (xs[a] != xs[b]) return xs[a] < xs[b]; return a < b; });
        for (int l = 0; l < N; ) {
            int r = l;
            while (r < N && xs[idx[r]] == xs[idx[l]]) ++r;
            int prev = l;
            for (int q = l; q < r; ++q) {
                int i = idx[q], rk = yrank[i];
                int lt = fw.sumPrefix(rk - 1);
                int le = fw.sumPrefix(rk);
                SW[i] = lt;
                NW[i] = prev - le;
            }
            for (int q = l; q < r; ++q) fw.add(yrank[idx[q]], 1);
            l = r;
        }
        fw.init(M);
        for (int r = N; r > 0; ) {
            int l = r - 1;
            while (l > 0 && xs[idx[l - 1]] == xs[idx[r - 1]]) --l;
            int prev = N - r;
            for (int q = l; q < r; ++q) {
                int i = idx[q], rk = yrank[i];
                int lt = fw.sumPrefix(rk - 1);
                int le = fw.sumPrefix(rk);
                SE[i] = lt;
                NE[i] = prev - le;
            }
            for (int q = l; q < r; ++q) fw.add(yrank[idx[q]], 1);
            r = l;
        }
        ll sumPairs = 0;
        for (int i = 0; i < N; ++i) {
            ll total = C2((ll)N - 1);
            ll badX = C2(Lx[i]) + C2(Rx[i]);
            ll badY = C2(Ly[i]) + C2(Ry[i]);
            ll interBad = C2(SW[i]) + C2(NW[i]) + C2(SE[i]) + C2(NE[i]);
            sumPairs += total - badX - badY + interBad;
        }
        printf("%lld\n", 2 * sumPairs);
    }
    return 0;
}
