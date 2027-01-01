#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long ull;
typedef __uint128_t u128;

static vector<int> PR;   // primes up to 100000

static void sievePrimes(int lim) {
    vector<char> comp(lim + 1, 0);
    for (int i = 2; i <= lim; i++) {
        if (!comp[i]) {
            PR.push_back(i);
            if ((long long)i * i <= lim)
                for (long long j = (long long)i * i; j <= lim; j += i) comp[(size_t)j] = 1;
        }
    }
}

static ull mulmod(ull a, ull b, ull m) { return (ull)((u128)a * b % m); }

static ull powmod(ull a, ull e, ull m) {
    ull r = 1 % m;
    a %= m;
    while (e) {
        if (e & 1) r = mulmod(r, a, m);
        a = mulmod(a, a, m);
        e >>= 1;
    }
    return r;
}

static bool isPrime64(ull n) {
    if (n < 2) return false;
    static const int small[12] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37};
    for (int i = 0; i < 12; i++) {
        if (n % (ull)small[i] == 0) return n == (ull)small[i];
    }
    ull d = n - 1;
    int s = 0;
    while ((d & 1) == 0) { d >>= 1; s++; }
    for (int i = 0; i < 12; i++) {
        ull a = (ull)small[i];
        if (a >= n) break;
        ull x = powmod(a, d, n);
        if (x == 1 || x == n - 1) continue;
        bool ok = false;
        for (int r = 1; r < s; r++) {
            x = mulmod(x, x, n);
            if (x == n - 1) { ok = true; break; }
        }
        if (!ok) return false;
    }
    return true;
}

struct Candidate { ull p; int a; ull d; };

static ull N;
static vector<vector<pair<int,ull> > > groups;   // per prime: list of (a, d)
static vector<ull> gpr;                           // prime of each group
static vector<ull> divVal;                        // divisor values
static unordered_map<ull,int> divIdx;
static vector<vector<long long> > memo;           // -1 not computed, -2 impossible, >=0 min multiplier
static int G, D;

static long long solve(int g, int ri) {
    ull R = divVal[ri];
    if (R == 1) return 1;
    if (g >= G) return -2;
    long long &m = memo[g][ri];
    if (m != -1) return m;
    long long res = solve(g + 1, ri);            // skip this prime
    const vector<pair<int,ull> > &cs = groups[g];
    ull p = gpr[g];
    for (size_t k = 0; k < cs.size(); k++) {
        ull d = cs[k].second;
        if (R % d != 0) continue;
        int ni = divIdx[R / d];
        long long sub = solve(g + 1, ni);
        if (sub == -2) continue;
        ull pw = 1;
        bool over = false;
        for (int t = 0; t < cs[k].first; t++) {
            if (pw > (~0ULL) / p) { over = true; break; }
            pw *= p;
        }
        if (over) continue;
        long long cand;
        if ((ull)sub > (~0ULL) / pw) continue;
        cand = (long long)((ull)sub * pw);
        if (res == -2 || cand < res) res = cand;
    }
    m = res;
    return res;
}

static void factorN(ull n, vector<pair<ull,int>> &f) {
    f.clear();
    for (size_t i = 0; i < PR.size(); i++) {
        ull p = (ull)PR[i];
        if (p * p > n) break;
        if (n % p == 0) {
            int a = 0;
            while (n % p == 0) { n /= p; a++; }
            f.push_back(make_pair(p, a));
        }
    }
    if (n > 1) f.push_back(make_pair(n, 1));
}

static void enumDivisors(const vector<pair<ull,int>> &f, size_t i, ull cur, vector<ull> &out) {
    if (i == f.size()) { out.push_back(cur); return; }
    ull v = 1;
    for (int k = 0; k <= f[i].second; k++) { enumDivisors(f, i + 1, cur * v, out); v *= f[i].first; }
}

int main() {
    sievePrimes(100000);
    int T;
    if (scanf("%d", &T) != 1) return 0;
    const ull LIM = 10000000000ULL;   // N <= 1e10
    vector<int> tiny;
    for (size_t i = 0; i < PR.size() && PR[i] < 1000; i++) tiny.push_back(PR[i]);

    while (T--) {
        ull n;
        if (scanf("%llu", &n) != 1) return 0;
        if (n == 1) { printf("1\n"); continue; }
        N = n;
        vector<pair<ull,int>> fn;
        factorN(n, fn);
        vector<ull> divs;
        enumDivisors(fn, 0, 1, divs);

        // candidates: prime powers p^a with 1+p^a dividing N
        vector<pair<ull, pair<int,ull> > > cl;
        for (size_t i = 0; i < PR.size(); i++) {
            ull p = (ull)PR[i];
            ull v = p;
            int a = 1;
            while (v + 1 <= LIM) {
                if (N % (v + 1) == 0) cl.push_back(make_pair(p, make_pair(a, v + 1)));
                if (v > (LIM - 1) / p) break;
                v *= p; a++;
            }
        }
        // primes p > 1e5 can only appear with exponent 1: d-1 = p, d | N
        for (size_t i = 0; i < divs.size(); i++) {
            ull d = divs[i];
            if (d < 2) continue;
            ull t = d - 1;
            if (t <= 100000ULL) continue;
            if (isPrime64(t)) cl.push_back(make_pair(t, make_pair(1, d)));
        }
        sort(cl.begin(), cl.end());
        groups.clear();
        gpr.clear();
        for (size_t i = 0; i < cl.size(); i++) {
            if (gpr.empty() || gpr.back() != cl[i].first) { gpr.push_back(cl[i].first); groups.push_back(vector<pair<int,ull> >()); }
            groups.back().push_back(cl[i].second);
        }
        G = (int)gpr.size();
        if (G == 0) { printf("-1\n"); continue; }
        divVal = divs;
        sort(divVal.begin(), divVal.end());
        divVal.erase(unique(divVal.begin(), divVal.end()), divVal.end());
        D = (int)divVal.size();
        divIdx.clear();
        for (int i = 0; i < D; i++) divIdx[divVal[i]] = i;
        memo.assign(G, vector<long long>(D, -1));
        long long ans = solve(0, divIdx[N]);
        if (ans < 0) printf("-1\n");
        else printf("%lld\n", ans);
    }
    return 0;
}
