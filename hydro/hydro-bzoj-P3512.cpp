#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static const int MOD = 1000000007;
static const ll INV2 = 500000004LL;

/* ---------- global tables ---------- */
static int L;                 /* linear-sieve limit */
static int n, m;
static vector<int> lp;        /* lowest prime factor, size L+1 */
static vector<int> phi_;      /* phi, size L+1 */
static vector<int> pre;       /* prefix sum of phi mod MOD */
static vector<int> radv;      /* rad(k) for k<=n */
static vector<int> quot;      /* k/rad(k) for k<=n */

/* ---------- flat open-addressing hash: uint64 key -> int ---------- */
static size_t HMSK;
static size_t hcnt;
static vector<unsigned long long> HKEY;
static vector<int> HVAL;
static inline size_t hmHash(unsigned long long k);
static void hmRebuild(size_t sz) {
    vector<unsigned long long> ok;
    vector<int> ov;
    ok.swap(HKEY);
    ov.swap(HVAL);
    HMSK = sz - 1;
    HKEY.assign(sz, 0ULL);
    HVAL.assign(sz, 0);
    for (size_t i = 0; i < ok.size(); i++) {
        if (!ok[i]) continue;
        size_t j = hmHash(ok[i]);
        while (HKEY[j]) j = (j + 1) & HMSK;
        HKEY[j] = ok[i];
        HVAL[j] = ov[i];
    }
}
static void hmInit(int bits) {
    size_t sz = (size_t)1 << bits;
    HMSK = sz - 1;
    hcnt = 0;
    HKEY.assign(sz, 0ULL);
    HVAL.assign(sz, 0);
}
static inline size_t hmHash(unsigned long long k) {
    k ^= k >> 33; k *= 0xff51afd7ed558ccdULL; k ^= k >> 33;
    return (size_t)k & HMSK;
}
static inline int* hmFind(unsigned long long k) {
    size_t i = hmHash(k);
    while (HKEY[i]) {
        if (HKEY[i] == k) return &HVAL[i];
        i = (i + 1) & HMSK;
    }
    return 0;
}
static inline void hmInsert(unsigned long long k, int v) {
    if ((hcnt + 1) * 4 >= (HMSK + 1) * 3) hmRebuild((HMSK + 1) * 2);
    size_t i = hmHash(k);
    while (HKEY[i]) i = (i + 1) & HMSK;
    HKEY[i] = k;
    HVAL[i] = v;
    hcnt++;
}

/* ---------- Du Jiao sieve: Phi(x) = sum_{i<=x} phi(i) mod MOD ---------- */
static unordered_map<int, int> bigMemo;
static int Phi(int x) {
    if (x <= L) return pre[x];
    unordered_map<int, int>::iterator it = bigMemo.find(x);
    if (it != bigMemo.end()) return it->second;
    ll res = (ll)(x % MOD) * ((x + 1LL) % MOD) % MOD * INV2 % MOD;
    for (ll l = 2, r; l <= x; l = r + 1) {
        int q = (int)(x / l);
        r = x / q;
        res -= (ll)((r - l + 1) % MOD) * Phi(q) % MOD;
        res %= MOD;
        if (res < 0) res += MOD;
    }
    int v = (int)(res % MOD);
    bigMemo[x] = v;
    return v;
}

/* ---------- F(s,m) = sum_{i=1..m} phi(i*s), s squarefree ---------- */
static int F(int s, int mm) {
    if (mm == 0) return 0;
    if (s == 1) return Phi(mm);
    unsigned long long key = ((unsigned long long)(unsigned)s << 32) | (unsigned)mm;
    int *hit = hmFind(key);
    if (hit) return *hit;
    int ds[64];
    int ps[8], np = 0, x = s;
    while (x > 1) {
        int p = lp[x];
        ps[np++] = p;
        while (x % p == 0) x /= p;
    }
    int cnt = 1;
    ds[0] = 1;
    for (int i = 0; i < np; i++) {
        int p = ps[i];
        for (int j = 0; j < cnt; j++) ds[cnt + j] = ds[j] * p;
        cnt <<= 1;
    }
    ll res = 0;
    for (int i = 0; i < cnt; i++) {
        int d = ds[i];
        res += (ll)phi_[s / d] * F(d, mm / d) % MOD;
    }
    int val = (int)(res % MOD);
    hmInsert(key, val);
    return val;
}

int main() {
    if (!(cin >> n >> m)) return 0;
    if (n <= 0 || m <= 0) { printf("0\n"); return 0; }
    /* phi table must cover every rad(k) (<= n); a table up to min(m,1e6)
       also absorbs most Du Jiao sieve queries. */
    L = n;
    {
        int want = 1000000;
        if (want > m) want = m;
        if (L < want) L = want;
    }
    lp.assign(L + 1, 0);
    phi_.assign(L + 1, 0);
    phi_[1] = 1;
    {
        vector<int> primes;
        primes.reserve(80000);
        for (int i = 2; i <= L; i++) {
            if (!lp[i]) { lp[i] = i; primes.push_back(i); phi_[i] = i - 1; }
            for (size_t j = 0; j < primes.size(); j++) {
                int p = primes[j];
                ll v = (ll)i * p;
                if (v > L) break;
                lp[(int)v] = p;
                if (i % p == 0) { phi_[(int)v] = phi_[i] * p; break; }
                phi_[(int)v] = phi_[i] * (p - 1);
            }
        }
    }
    pre.assign(L + 1, 0);
    for (int i = 1; i <= L; i++) {
        pre[i] = pre[i - 1] + phi_[i];
        if (pre[i] >= MOD) pre[i] -= MOD;
    }
    radv.assign(n + 1, 1);
    quot.assign(n + 1, 1);
    for (int k = 2; k <= n; k++) {
        int p = lp[k], q = k / p;
        if (q % p == 0) { quot[k] = quot[q] * p; radv[k] = radv[q]; }
        else { quot[k] = quot[q]; radv[k] = radv[q] * p; }
    }
    hmInit(20);                /* 1<<20 slots */
    bigMemo.reserve(4096);
    ll ans = 0;
    for (int k = 1; k <= n; k++) {
        ans += (ll)quot[k] * F(radv[k], m) % MOD;
        if (ans >= (ll)MOD * 64) ans %= MOD;
    }
    printf("%d\n", (int)(ans % MOD));
    return 0;
}
