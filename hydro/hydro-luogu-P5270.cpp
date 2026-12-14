#include <bits/stdc++.h>
using namespace std;

struct HH {
    unsigned long long a, b;
    HH() : a(0), b(0) {}
    HH(unsigned long long x, unsigned long long y) : a(x), b(y) {}
};

static inline HH operator+(const HH &x, const HH &y) {
    return HH(x.a + y.a, x.b + y.b);
}
static inline HH operator-(const HH &x, const HH &y) {
    return HH(x.a - y.a, x.b - y.b);
}
static inline HH& operator+=(HH &x, const HH &y) {
    x.a += y.a;
    x.b += y.b;
    return x;
}

static unsigned long long splitmix64(unsigned long long x) {
    x += 0x9e3779b97f4a7c15ULL;
    x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
    x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
    return x ^ (x >> 31);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    const int MAXC = 100000;
    vector<unsigned long long> w1(MAXC + 1), w2(MAXC + 1);
    for (int c = 0; c <= MAXC; ++c) {
        w1[c] = splitmix64((unsigned long long)c + 0x123456789abcdef0ULL);
        w2[c] = splitmix64((unsigned long long)c + 0xfedcba9876543210ULL);
    }

    long long n, T, Q;
    if (!(cin >> n >> T >> Q)) return 0;

    if (T == 0) {
        cout << Q << '\n';
        return 0;
    }

    HH target;
    for (long long i = 0; i < T; ++i) {
        int x;
        cin >> x;
        target.a += w1[x];
        target.b += w2[x];
    }

    vector<long long> len(n);
    vector<vector<HH>> pref(n);

    for (long long i = 0; i < n; ++i) {
        long long l;
        cin >> l;
        len[i] = l;
        pref[i].resize((size_t)l + 1);
        pref[i][0] = HH();
        for (long long j = 0; j < l; ++j) {
            int x;
            cin >> x;
            pref[i][j + 1] = pref[i][j] + HH(w1[x], w2[x]);
        }
    }

    long long m;
    cin >> m;
    vector<int> R(m);
    for (long long i = 0; i < m; ++i) {
        cin >> R[i];
        --R[i];
    }

    vector<long long> P(m + 1, 0);
    vector<HH> PH(m + 1, HH());
    for (long long i = 1; i <= m; ++i) {
        int id = R[i - 1];
        P[i] = P[i - 1] + len[id];
        PH[i] = PH[i - 1] + pref[id][(size_t)len[id]];
    }

    long long L = P[m];
    if (L == 0) {
        cout << 0 << '\n';
        return 0;
    }

    HH Hperiod = PH[m];

    auto hashRem = [&](long long rem) -> HH {
        if (rem == 0) return HH();
        int pos = (int)(lower_bound(P.begin(), P.end(), rem) - P.begin());
        long long before = P[pos - 1];
        int id = R[pos - 1];
        return PH[pos - 1] + pref[id][(size_t)(rem - before)];
    };

    auto hashPrefix = [&](long long x) -> HH {
        if (x <= 0) return HH();
        long long q = x / L;
        long long rem = x % L;
        HH res = Hperiod;
        res.a *= (unsigned long long)q;
        res.b *= (unsigned long long)q;
        return res + hashRem(rem);
    };

    long long ans = 0;

    for (long long r = 1; r <= m; ++r) {
        if (r > Q) break;
        long long plen = P[r];
        long long q0;
        if (plen >= T) {
            q0 = 0;
        } else {
            long long need = T - plen;
            q0 = (need + L - 1) / L;
        }

        long long qmax = (Q - r) / m;
        if (qmax < q0) continue;

        long long x = q0 * L + plen;
        HH win = hashPrefix(x) - hashPrefix(x - T);
        if (win.a == target.a && win.b == target.b) {
            ans += (qmax - q0 + 1);
        }
    }

    cout << ans << '\n';
    return 0;
}
