#include <bits/stdc++.h>
using namespace std;

static const long long NEG = -(1LL << 60);

struct BITMax {
    int n;
    vector<long long> t;
    BITMax(int n): n(n), t(n + 1, NEG) {}
    void upd(int i, long long v) {
        for (; i <= n; i += i & -i) t[i] = max(t[i], v);
    }
    long long qry(int i) {
        long long v = NEG;
        for (; i > 0; i -= i & -i) v = max(v, t[i]);
        return v;
    }
};

int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    long long K, M, D, A;
    int N;
    cin >> K >> M >> D >> A >> N;
    vector<long long> x(N + 2), b(N + 2, 0);
    x[0] = K;
    for (int i = 1; i <= N; i++) cin >> x[i] >> b[i];
    x[N + 1] = M;

    vector<long long> qv(N + 2), rv(N + 2);
    vector<long long> vals;
    for (int i = 0; i <= N + 1; i++) {
        qv[i] = x[i] / D;
        rv[i] = x[i] % D;
        vals.push_back(rv[i]);
    }
    sort(vals.begin(), vals.end());
    vals.erase(unique(vals.begin(), vals.end()), vals.end());
    int U = (int)vals.size();
    auto rank = [&](long long r) {
        return int(lower_bound(vals.begin(), vals.end(), r) - vals.begin()) + 1;
    };

    BITMax low(U), high(U);
    vector<long long> f(N + 2, NEG);
    f[0] = 0;
    int r0 = rank(rv[0]);
    long long g0 = f[0] + A * qv[0];
    low.upd(r0, g0);
    high.upd(U - r0 + 1, g0);

    for (int i = 1; i <= N + 1; i++) {
        int ri = rank(rv[i]);
        long long candLow = low.qry(ri - 1) - A;
        long long candHigh = high.qry(U - ri + 1);
        long long best = max(candLow, candHigh);
        f[i] = b[i] + best - A * qv[i];
        long long g = f[i] + A * qv[i];
        low.upd(ri, g);
        high.upd(U - ri + 1, g);
    }
    cout << f[N + 1] << "\n";
    return 0;
}
// Time: O(N log N), Memory: O(N)
