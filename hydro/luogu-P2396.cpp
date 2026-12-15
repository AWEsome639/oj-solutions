#include <bits/stdc++.h>
using namespace std;

static const int MOD = 1000000007;

struct Entry {
    long long s;
    long long u;
    int k;
    int l;
};

bool cmpEntry(const Entry &a, const Entry &b) {
    if (a.s != b.s) return a.s < b.s;
    if (a.u != b.u) return a.u < b.u;
    if (a.k != b.k) return a.k < b.k;
    return a.l < b.l;
}

struct KeyLess {
    bool operator()(const Entry &e, const pair<long long, long long> &key) const {
        if (e.s != key.first) return e.s < key.first;
        return e.u < key.second;
    }
};

struct KeyLessUpper {
    bool operator()(const pair<long long, long long> &key, const Entry &e) const {
        if (key.first != e.s) return key.first < e.s;
        return key.second < e.u;
    }
};

void generateAssignments(const vector<long long> &v, vector<Entry> &out) {
    int h = (int)v.size();
    int total = 1;
    for (int i = 0; i < h; ++i) total *= 3;

    out.clear();
    out.reserve(total);

    for (int code = 0; code < total; ++code) {
        int x = code;
        long long s = 0, u = 0;
        int k = 0, l = 0;

        for (int i = 0; i < h; ++i) {
            int d = x % 3;
            x /= 3;

            if (d == 1) {
                s += v[i];
                ++k;
            } else if (d == 2) {
                u += v[i];
                ++l;
            }
        }

        Entry e;
        e.s = s;
        e.u = u;
        e.k = k;
        e.l = l;
        out.push_back(e);
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    if (!(cin >> n)) return 0;

    vector<long long> a(n);
    for (int i = 0; i < n; ++i) cin >> a[i];

    int m;
    cin >> m;

    vector<long long> bad(m);
    for (int i = 0; i < m; ++i) cin >> bad[i];

    sort(bad.begin(), bad.end());
    bad.erase(unique(bad.begin(), bad.end()), bad.end());

    vector<long long> fact(n + 1);
    fact[0] = 1;
    for (int i = 1; i <= n; ++i) {
        fact[i] = fact[i - 1] * i % MOD;
    }

    if (bad.empty()) {
        cout << fact[n] << '\n';
        return 0;
    }

    int nL = n / 2;
    int nR = n - nL;

    vector<long long> aL(a.begin(), a.begin() + nL);
    vector<long long> aR(a.begin() + nL, a.end());

    int szL = 1 << nL;
    int szR = 1 << nR;

    vector<long long> sumL(szL), sumR(szR);
    vector<int> cntL(szL), cntR(szR);

    for (int mask = 0; mask < szL; ++mask) {
        long long s = 0;
        int c = 0;

        for (int i = 0; i < nL; ++i) {
            if (mask & (1 << i)) {
                s += aL[i];
                ++c;
            }
        }

        sumL[mask] = s;
        cntL[mask] = c;
    }

    for (int mask = 0; mask < szR; ++mask) {
        long long s = 0;
        int c = 0;

        for (int i = 0; i < nR; ++i) {
            if (mask & (1 << i)) {
                s += aR[i];
                ++c;
            }
        }

        sumR[mask] = s;
        cntR[mask] = c;
    }

    long long A0 = 0, A1 = 0;
    bool two = ((int)bad.size() >= 2);

    long long b0 = bad[0];
    long long b1 = two ? bad[1] : -1;

    for (int i = 0; i < szL; ++i) {
        for (int j = 0; j < szR; ++j) {
            long long s = sumL[i] + sumR[j];

            if (s == b0 || (two && s == b1)) {
                int k = cntL[i] + cntR[j];
                long long w = fact[k] * fact[n - k] % MOD;

                if (s == b0) {
                    A0 += w;
                    if (A0 >= MOD) A0 -= MOD;
                }

                if (two && s == b1) {
                    A1 += w;
                    if (A1 >= MOD) A1 -= MOD;
                }
            }
        }
    }

    long long ans = fact[n];
    ans = (ans - A0 + MOD) % MOD;

    if (two) {
        ans = (ans - A1 + MOD) % MOD;

        long long d = b1 - b0;

        vector<Entry> left, right;
        generateAssignments(aL, left);
        generateAssignments(aR, right);

        sort(left.begin(), left.end(), cmpEntry);
        sort(right.begin(), right.end(), cmpEntry);

        long long both = 0;
        int i = 0;
        int leftSize = (int)left.size();

        while (i < leftSize) {
            int j = i + 1;

            while (j < leftSize &&
                   left[j].s == left[i].s &&
                   left[j].u == left[i].u &&
                   left[j].k == left[i].k &&
                   left[j].l == left[i].l) {
                ++j;
            }

            long long cntLeft = j - i;
            long long needS = b0 - left[i].s;
            long long needU = d - left[i].u;

            pair<long long, long long> key = make_pair(needS, needU);

            auto lo = lower_bound(right.begin(), right.end(), key, KeyLess());
            auto hi = upper_bound(right.begin(), right.end(), key, KeyLessUpper());

            for (auto it = lo; it != hi; ) {
                int kk = it->k;
                int ll = it->l;

                auto it2 = it + 1;
                while (it2 != hi && it2->k == kk && it2->l == ll) {
                    ++it2;
                }

                long long cntRight = it2 - it;

                int tk = left[i].k + kk;
                int tl = left[i].l + ll;

                if (tk + tl <= n) {
                    long long w = fact[tk] * fact[tl] % MOD;
                    w = w * fact[n - tk - tl] % MOD;

                    long long ways = (cntLeft % MOD) * (cntRight % MOD) % MOD;
                    ways = ways * w % MOD;

                    both += ways;
                    if (both >= MOD) both -= MOD;
                }

                it = it2;
            }

            i = j;
        }

        ans = (ans + both) % MOD;
    }

    cout << ans << '\n';
    return 0;
}
