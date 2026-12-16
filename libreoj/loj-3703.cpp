#include <bits/stdc++.h>
using namespace std;

static const int MOD = 998244353;
static const int MAXV = 2000;
static const int B = 13;
static const int M = 1 << B;

static long long modpow(long long a, long long e) {
    long long r = 1;
    while (e > 0) {
        if (e & 1) r = r * a % MOD;
        a = a * a % MOD;
        e >>= 1;
    }
    return r;
}

int main() {
    freopen("card.in", "r", stdin);
    freopen("card.out", "w", stdout);
    int n;
    if (scanf("%d", &n) != 1) return 0;
    vector<int> cnt(MAXV + 1, 0);
    for (int i = 0; i < n; i++) {
        int s;
        scanf("%d", &s);
        cnt[s]++;
    }
    vector<int> pow2(n + 1, 1);
    for (int i = 1; i <= n; i++) pow2[i] = (int)(2LL * pow2[i - 1] % MOD);

    // sieve primes
    vector<int> primes;
    vector<bool> isComp(MAXV + 1, false);
    for (int i = 2; i <= MAXV; i++) {
        if (!isComp[i]) {
            primes.push_back(i);
            for (int j = i * i; j <= MAXV; j += i) isComp[j] = true;
        }
    }
    int smallIdx[2001];
    int classOf[2001];
    for (int i = 0; i <= MAXV; i++) { smallIdx[i] = -1; classOf[i] = -1; }
    vector<int> smallPrimes, largePrimes;
    for (size_t i = 0; i < primes.size(); i++) {
        int p = primes[i];
        if (p < 43) {
            smallIdx[p] = (int)smallPrimes.size();
            smallPrimes.push_back(p);
        } else {
            classOf[p] = (int)largePrimes.size();
            largePrimes.push_back(p);
        }
    }
    int C = (int)largePrimes.size();

    vector<int> S(M, 1);
    vector<int> G((size_t)C * M, 1);
    vector<int> classCards(C, 0);

    for (int v = 1; v <= MAXV; v++) {
        if (!cnt[v]) continue;
        int r = v;
        int mask = 0;
        for (int b = 0; b < (int)smallPrimes.size(); b++) {
            int p = smallPrimes[b];
            if (r % p == 0) {
                mask |= 1 << b;
                while (r % p == 0) r /= p;
            }
        }
        int cls = -1;
        if (r > 1) {
            int t = r;
            if (t == 43 * 43) t = 43;
            cls = classOf[t];
            classCards[cls] += cnt[v];
        }
        int p2 = pow2[cnt[v]];
        // apply factor p2 to all supersets of mask
        if (cls < 0) {
            for (int j = mask; j < M; j = (j + 1) | mask) {
                S[j] = (int)((long long)S[j] * p2 % MOD);
            }
        } else {
            int* grow = &G[(size_t)cls * M];
            for (int j = mask; j < M; j = (j + 1) | mask) {
                S[j] = (int)((long long)S[j] * p2 % MOD);
                grow[j] = (int)((long long)grow[j] * p2 % MOD);
            }
        }
    }

    // Convert each G row into H = (G-1)/G
    vector<int> pref(M + 1);
    for (int c = 0; c < C; c++) {
        int* row = &G[(size_t)c * M];
        pref[0] = 1;
        for (int j = 0; j < M; j++) pref[j + 1] = (int)((long long)pref[j] * row[j] % MOD);
        long long invProd = modpow(pref[M], MOD - 2);
        for (int j = M - 1; j >= 0; j--) {
            int orig = row[j];
            long long invRow = (long long)pref[j] * invProd % MOD;
            row[j] = (int)((long long)(orig - 1 + MOD) % MOD * invRow % MOD);
            invProd = invProd * orig % MOD;
        }
    }

    vector<int> pc(M, 0);
    for (int j = 1; j < M; j++) pc[j] = pc[j >> 1] + (j & 1);

    int m;
    scanf("%d", &m);
    map<vector<int>, int> cache;
    vector<int> prod(M);
    vector<int> active;
    active.reserve(M);
    for (int qi = 0; qi < m; qi++) {
        int c;
        scanf("%d", &c);
        vector<int> ps(c);
        for (int j = 0; j < c; j++) scanf("%d", &ps[j]);
        sort(ps.begin(), ps.end());
        ps.erase(unique(ps.begin(), ps.end()), ps.end());
        int now = 0;
        vector<int> clsList;
        bool impossible = false;
        for (size_t j = 0; j < ps.size(); j++) {
            int p = ps[j];
            if (p < 43) {
                int b = smallIdx[p];
                if (b < 0) { impossible = true; break; }
                now |= 1 << b;
            } else {
                int cl = (p <= MAXV) ? classOf[p] : -1;
                if (cl < 0 || classCards[cl] == 0) { impossible = true; break; }
                clsList.push_back(cl);
            }
        }
        if (impossible) {
            printf("0\n");
            continue;
        }
        map<vector<int>, int>::iterator it = cache.find(ps);
        if (it != cache.end()) {
            printf("%d\n", it->second);
            continue;
        }
        long long ans = 0;
        if (now == M - 1) {
            for (int j = 0; j < M; j++) prod[j] = S[j];
            for (size_t t = 0; t < clsList.size(); t++) {
                const int* hrow = &G[(size_t)clsList[t] * M];
                for (int j = 0; j < M; j++) {
                    prod[j] = (int)((long long)prod[j] * hrow[j] % MOD);
                }
            }
            for (int j = 0; j < M; j++) {
                if (pc[(M - 1) ^ j] & 1) ans -= prod[j];
                else ans += prod[j];
            }
        } else {
            int comp = (M - 1) ^ now;
            active.clear();
            for (int j = 0; j < M; j++) {
                if ((j & comp) == comp) active.push_back(j);
            }
            for (size_t idx = 0; idx < active.size(); idx++) {
                int j = active[idx];
                prod[j] = S[j];
            }
            for (size_t t = 0; t < clsList.size(); t++) {
                const int* hrow = &G[(size_t)clsList[t] * M];
                for (size_t idx = 0; idx < active.size(); idx++) {
                    int j = active[idx];
                    prod[j] = (int)((long long)prod[j] * hrow[j] % MOD);
                }
            }
            for (size_t idx = 0; idx < active.size(); idx++) {
                int j = active[idx];
                if (pc[now & ~j] & 1) ans -= prod[j];
                else ans += prod[j];
            }
        }
        ans %= MOD;
        if (ans < 0) ans += MOD;
        cache[ps] = (int)ans;
        printf("%lld\n", ans);
    }
    return 0;
}
