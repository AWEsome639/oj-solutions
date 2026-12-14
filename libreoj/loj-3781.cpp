#include <bits/stdc++.h>
using namespace std;

int n;
vector<long long> h, v;
vector<int> rk, rvk;

struct BIT {
    int N;
    vector<int> mx;
    vector<double> cnt;
    vector<int> touched;
    BIT(int n) : N(n), mx(n + 2, 0), cnt(n + 2, 0.0) {}
    void upd(int r, int len, double c) {
        for (int x = r; x <= N; x += x & -x) {
            if (len > mx[x]) { mx[x] = len; cnt[x] = c; }
            else if (len == mx[x]) cnt[x] += c;
            touched.push_back(x);
        }
    }
    void qry(int r, int &best, double &c) {
        best = 0; c = 0.0;
        for (int x = r; x > 0; x -= x & -x) {
            if (mx[x] > best) { best = mx[x]; c = cnt[x]; }
            else if (mx[x] == best) c += cnt[x];
        }
    }
    void clear() {
        for (int x : touched) { mx[x] = 0; cnt[x] = 0.0; }
        touched.clear();
    }
};

// mode 0: non-increasing chain (h pred >= cur, v pred >= cur)
// mode 1: non-decreasing chain (h pred <= cur, v pred <= cur)
void cdq(int l, int r, int mode, vector<int> &F, vector<double> &CF, BIT &bit) {
    if (l == r) return;
    int mid = (l + r) / 2;
    cdq(l, mid, mode, F, CF, bit);
    vector<int> L, R;
    for (int i = l; i <= mid; ++i) L.push_back(i);
    for (int i = mid + 1; i <= r; ++i) R.push_back(i);
    if (mode == 0) {
        sort(L.begin(), L.end(), [&](int a, int b) { return h[a] > h[b]; });
        sort(R.begin(), R.end(), [&](int a, int b) { return h[a] > h[b]; });
    } else {
        sort(L.begin(), L.end(), [&](int a, int b) { return h[a] < h[b]; });
        sort(R.begin(), R.end(), [&](int a, int b) { return h[a] < h[b]; });
    }
    int p = 0;
    for (int j : R) {
        while (p < (int)L.size() &&
               (mode == 0 ? h[L[p]] >= h[j] : h[L[p]] <= h[j])) {
            bit.upd(mode == 0 ? rvk[L[p]] : rk[L[p]], F[L[p]], CF[L[p]]);
            ++p;
        }
        int best; double c;
        bit.qry(mode == 0 ? rvk[j] : rk[j], best, c);
        int cand = best + 1;
        if (cand > F[j]) { F[j] = cand; CF[j] = c; }
        else if (cand == F[j]) CF[j] += c;
    }
    bit.clear();
    cdq(mid + 1, r, mode, F, CF, bit);
}

int main() {
    scanf("%d", &n);
    h.resize(n + 1); v.resize(n + 1);
    vector<long long> vals;
    for (int i = 1; i <= n; ++i) {
        scanf("%lld %lld", &h[i], &v[i]);
        vals.push_back(v[i]);
    }
    sort(vals.begin(), vals.end());
    vals.erase(unique(vals.begin(), vals.end()), vals.end());
    int V = (int)vals.size();
    rk.resize(n + 1); rvk.resize(n + 1);
    for (int i = 1; i <= n; ++i) {
        int r = int(lower_bound(vals.begin(), vals.end(), v[i]) - vals.begin()) + 1;
        rk[i] = r; rvk[i] = V + 1 - r;
    }

    vector<int> F(n + 1, 1), G(n + 1, 1);
    vector<double> CF(n + 1, 1.0), CG(n + 1, 1.0);
    BIT b(V);
    cdq(1, n, 0, F, CF, b);

    // reverse index for starting chains
    vector<long long> h2(n + 1), v2(n + 1);
    for (int i = 1; i <= n; ++i) { h2[i] = h[n + 1 - i]; v2[i] = v[n + 1 - i]; }
    vector<long long> vals2 = v2;
    sort(vals2.begin(), vals2.end());
    vals2.erase(unique(vals2.begin(), vals2.end()), vals2.end());
    int V2 = (int)vals2.size();
    vector<int> rk2(n + 1);
    for (int i = 1; i <= n; ++i) {
        rk2[i] = int(lower_bound(vals2.begin(), vals2.end(), v2[i]) - vals2.begin()) + 1;
    }
    // temporarily swap globals
    vector<long long> hh = h, vv = v;
    vector<int> rkk = rk;
    h = h2; v = v2; rk = rk2;
    BIT b2(V2);
    cdq(1, n, 1, G, CG, b2);
    h = hh; v = vv; rk = rkk;

    vector<int> Greg(n + 1);
    vector<double> CGreg(n + 1);
    for (int i = 1; i <= n; ++i) {
        Greg[i] = G[n + 1 - i];
        CGreg[i] = CG[n + 1 - i];
    }

    int L = 0;
    for (int i = 1; i <= n; ++i) L = max(L, F[i]);
    double C = 0.0;
    for (int i = 1; i <= n; ++i) if (F[i] == L) C += CF[i];

    printf("%d\n", L);
    for (int i = 1; i <= n; ++i) {
        double prob = 0.0;
        if (F[i] + Greg[i] - 1 == L) prob = CF[i] * CGreg[i] / C;
        printf("%.5f%c", prob, i == n ? '\n' : ' ');
    }
    return 0;
}
// Time: O(n log^2 n), Memory: O(n)
