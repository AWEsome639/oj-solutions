#include <bits/stdc++.h>
using namespace std;

static const int MOD = 1000000007;

struct KeyFenwick {
    int n;
    vector<int> cnt;
    vector<long long> sum;

    void init(int n_) {
        n = n_;
        cnt.assign(n + 1, 0);
        sum.assign(n + 1, 0);
    }

    void add(int i, int dc, long long ds) {
        for (; i <= n; i += i & -i) {
            cnt[i] += dc;
            sum[i] += ds;
        }
    }

    void query(int i, int &c, long long &s) const {
        c = 0;
        s = 0;
        for (; i > 0; i -= i & -i) {
            c += cnt[i];
            s += sum[i];
        }
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    if (!(cin >> n >> m)) return 0;

    vector<int> a(n + 1), val(n + 1);
    for (int i = 1; i <= n; ++i) {
        cin >> a[i] >> val[i];
    }

    vector<int> qx(m), qy(m);
    for (int j = 0; j < m; ++j) {
        cin >> qx[j] >> qy[j];
    }

    vector<int> at(n + 1);
    for (int i = 1; i <= n; ++i) {
        at[i] = i;
    }

    // Collect every (position, key) pair that can ever appear.
    vector<pair<int, int> > pts;
    pts.reserve(n + 2 * m);

    for (int i = 1; i <= n; ++i) {
        pts.push_back(make_pair(i, a[i]));
    }

    for (int j = 0; j < m; ++j) {
        int p = qx[j], q = qy[j];
        if (p == q) continue;
        int u = at[p], w = at[q];
        pts.push_back(make_pair(p, a[w]));
        pts.push_back(make_pair(q, a[u]));
        at[p] = w;
        at[q] = u;
    }

    // Restore the initial state.
    for (int i = 1; i <= n; ++i) {
        at[i] = i;
    }

    vector<vector<int> > coord(n + 1);
    for (size_t t = 0; t < pts.size(); ++t) {
        int p = pts[t].first;
        int key = pts[t].second;
        for (int i = p; i <= n; i += i & -i) {
            coord[i].push_back(key);
        }
    }

    vector<vector<int> > bitCnt(n + 1);
    vector<vector<long long> > bitSum(n + 1);
    for (int i = 1; i <= n; ++i) {
        vector<int> &c = coord[i];
        sort(c.begin(), c.end());
        c.erase(unique(c.begin(), c.end()), c.end());
        bitCnt[i].assign(c.size() + 1, 0);
        bitSum[i].assign(c.size() + 1, 0);
    }

    // Add one point: position p now contributes dc books and dw total pages.
    auto addPoint = [&](int p, int key, int dc, long long dw) {
        for (int i = p; i <= n; i += i & -i) {
            int idx = int(lower_bound(coord[i].begin(), coord[i].end(), key) - coord[i].begin()) + 1;
            for (int j = idx; j < (int)bitCnt[i].size(); j += j & -j) {
                bitCnt[i][j] += dc;
                bitSum[i][j] += dw;
            }
        }
    };

    // Query positions [1, p] with key <= key.
    auto prefixQuery = [&](int p, int key, long long &c, long long &s) {
        c = 0;
        s = 0;
        for (int i = p; i > 0; i -= i & -i) {
            int idx = int(upper_bound(coord[i].begin(), coord[i].end(), key) - coord[i].begin());
            for (int j = idx; j > 0; j -= j & -j) {
                c += bitCnt[i][j];
                s += bitSum[i][j];
            }
        }
    };

    // Query positions [l, r] with key < limit.
    auto queryLess = [&](int l, int r, int limit, long long &c, long long &s) {
        if (l > r || limit <= 1) {
            c = 0;
            s = 0;
            return;
        }
        long long c1, s1, c2, s2;
        prefixQuery(r, limit - 1, c1, s1);
        prefixQuery(l - 1, limit - 1, c2, s2);
        c = c1 - c2;
        s = s1 - s2;
    };

    // Build the initial state.
    for (int p = 1; p <= n; ++p) {
        addPoint(p, a[p], 1, val[p]);
    }

    // Initial total annoyance.
    KeyFenwick fw;
    fw.init(n);
    long long total = 0;
    long long previousSum = 0;
    for (int p = 1; p <= n; ++p) {
        int c;
        long long s;
        fw.query(a[p] - 1, c, s);
        long long greaterCount = (long long)(p - 1) - c;
        long long greaterSum = previousSum - s;
        total += greaterSum + (long long)val[p] * greaterCount;
        fw.add(a[p], 1, val[p]);
        previousSum += val[p];
    }

    for (int j = 0; j < m; ++j) {
        int x = qx[j], y = qy[j];

        if (x != y) {
            int p0 = x, q0 = y;
            int u0 = at[p0], w0 = at[q0];
            int p = p0, q = q0;
            int u = u0, w = w0;
            int ku = a[u], kw = a[w];
            long long vu = val[u], vw = val[w];

            if (p > q) {
                swap(p, q);
                swap(u, w);
                swap(ku, kw);
                swap(vu, vw);
            }

            long long c1, s1, c2, s2;
            queryLess(p + 1, q - 1, ku, c1, s1);
            queryLess(p + 1, q - 1, kw, c2, s2);

            long long inside = (long long)(q - p - 1);
            long long delta = 2LL * (vw * c2 - vu * c1 + s2 - s1);
            delta += (vu - vw) * inside;

            if (ku < kw) {
                delta += vu + vw;
            } else {
                delta -= vu + vw;
            }

            total += delta;

            addPoint(p0, a[u0], -1, -(long long)val[u0]);
            addPoint(p0, a[w0], 1, val[w0]);
            addPoint(q0, a[w0], -1, -(long long)val[w0]);
            addPoint(q0, a[u0], 1, val[u0]);

            at[p0] = w0;
            at[q0] = u0;
        }

        long long answer = total % MOD;
        if (answer < 0) answer += MOD;
        cout << answer << '\n';
    }

    return 0;
}
