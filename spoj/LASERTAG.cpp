#include <bits/stdc++.h>
using namespace std;

struct Fenwick {
    int n;
    vector<int> a;
    Fenwick(int n) : n(n), a(n + 1, 0) {}
    void add(int i, int v) {
        for (; i <= n; i += i & -i) a[i] += v;
    }
    int query(int i) const {
        int s = 0;
        for (; i > 0; i -= i & -i) s += a[i];
        return s;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        vector<long long> x(n), y(n);
        vector<char> h(n);
        vector<long long> ys(n);
        vector<long long> Ry, Ly;
        for (int i = 0; i < n; ++i) {
            cin >> x[i] >> y[i] >> h[i];
            ys[i] = y[i];
            if (h[i] == 'R') Ry.push_back(y[i]);
            else Ly.push_back(y[i]);
        }

        sort(ys.begin(), ys.end());
        ys.erase(unique(ys.begin(), ys.end()), ys.end());
        sort(Ry.begin(), Ry.end());
        sort(Ly.begin(), Ly.end());
        auto rankOf = [&](long long v) {
            return int(lower_bound(ys.begin(), ys.end(), v) - ys.begin()) + 1;
        };
        auto below = [](const vector<long long>& s, long long v) {
            return int(lower_bound(s.begin(), s.end(), v) - s.begin());
        };

        vector<int> score(n, 0);

        // Same-hand: R counts R with x_j > x_i; L counts L with x_j < x_i.
        vector<int> orderR, orderL;
        for (int i = 0; i < n; ++i) {
            if (h[i] == 'R') orderR.push_back(i);
            else orderL.push_back(i);
        }
        sort(orderR.begin(), orderR.end(), [&](int a, int b) { return x[a] < x[b]; });
        sort(orderL.begin(), orderL.end(), [&](int a, int b) { return x[a] < x[b]; });
        for (int k = 0; k < (int)orderR.size(); ++k)
            score[orderR[k]] += (int)orderR.size() - 1 - k;
        for (int k = 0; k < (int)orderL.size(); ++k)
            score[orderL[k]] += k;

        // Cross-hand: scan by x ascending; Fenwick holds already-scanned points.
        int Rcnt = (int)Ry.size(), Lcnt = (int)Ly.size();
        vector<int> all(n);
        iota(all.begin(), all.end(), 0);
        sort(all.begin(), all.end(), [&](int a, int b) { return x[a] < x[b]; });

        Fenwick Rbit(ys.size()), Lbit(ys.size());
        int Rdone = 0, Ldone = 0;
        for (int idx : all) {
            int r = rankOf(y[idx]);
            if (h[idx] == 'R') {
                // i=R, j=L: score when (x_j-x_i)(y_j-y_i) > 0.
                int scannedLbelow = Lbit.query(r - 1);          // x_j<x_i, y_j<y_i
                int totalLabove = Lcnt - below(Ly, y[idx]);      // all L with y_j>y_i
                int scannedLabove = Ldone - Lbit.query(r);
                int unscannedLabove = totalLabove - scannedLabove; // x_j>x_i, y_j>y_i
                score[idx] += scannedLbelow + unscannedLabove;
                Rbit.add(r, 1);
                ++Rdone;
            } else {
                // i=L, j=R: score when (x_j-x_i)(y_j-y_i) < 0.
                int scannedRabove = Rdone - Rbit.query(r);        // x_j<x_i, y_j>y_i
                int totalRbelow = below(Ry, y[idx]);             // all R with y_j<y_i
                int unscannedRbelow = totalRbelow - Rbit.query(r - 1); // x_j>x_i, y_j<y_i
                score[idx] += scannedRabove + unscannedRbelow;
                Lbit.add(r, 1);
                ++Ldone;
            }
        }

        for (int i = 0; i < n; ++i) cout << score[i] << '\n';
    }
    return 0;
}
