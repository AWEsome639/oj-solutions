#include <bits/stdc++.h>
using namespace std;

static const long long MOD = 998244353;

struct FastIn {
    static const int SZ = 1 << 20;
    char buf[SZ];
    int pos, len;
    FastIn() : pos(0), len(0) {}
    inline char getch() {
        if (pos >= len) {
            len = (int)fread(buf, 1, SZ, stdin);
            pos = 0;
            if (len <= 0) return 0;
        }
        return buf[pos++];
    }
    inline bool nextLL(long long &out) {
        char c = getch();
        while (c && (c < '0' || c > '9') && c != '-') c = getch();
        if (!c) return false;
        int sign = 1;
        if (c == '-') { sign = -1; c = getch(); }
        long long x = 0;
        while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = getch(); }
        out = x * sign;
        return true;
    }
    inline int nextInt() {
        long long v; nextLL(v); return (int)v;
    }
};

inline long long modpow(long long a, long long e) {
    long long r = 1;
    while (e > 0) {
        if (e & 1) r = r * a % MOD;
        a = a * a % MOD;
        e >>= 1;
    }
    return r;
}

int main() {
    FastIn in;
    long long Tv;
    if (!in.nextLL(Tv)) return 0;
    int T = (int)Tv;
    vector<int> tn(T), tm(T), xoff(T), xlen(T);
    vector<long long> tl(T), tr(T);
    vector<int> allx;
    allx.reserve(2000000);
    int maxN = 0;
    for (int t = 0; t < T; t++) {
        int n = in.nextInt();
        int m = in.nextInt();
        long long l = 0, r = 0;
        in.nextLL(l); in.nextLL(r);
        tn[t] = n; tm[t] = m; tl[t] = l; tr[t] = r;
        xoff[t] = (int)allx.size();
        xlen[t] = n;
        for (int i = 0; i < n; i++) allx.push_back(in.nextInt());
        if (n + m + 2 > maxN) maxN = n + m + 2;
    }
    vector<int> fact(maxN + 1);
    fact[0] = 1;
    for (int i = 1; i <= maxN; i++) fact[i] = (int)((long long)fact[i - 1] * i % MOD);

    vector<long long> numer(T), den(T);
    vector<int> a;
    a.reserve(200005);
    for (int t = 0; t < T; t++) {
        int n = tn[t];
        long long m = tm[t];
        long long l = tl[t], r = tr[t];
        int *x = allx.data() + xoff[t];
        sort(x, x + n);
        a.clear();
        long long prod = 1;
        for (int i = 0; i < n; ) {
            int j = i + 1;
            while (j < n && x[j] == x[i]) j++;
            int c = j - i;
            if (x[i] >= l && x[i] <= r) a.push_back(c);
            else prod = prod * fact[c] % MOD;
            i = j;
        }
        sort(a.begin(), a.end());
        int p = (int)a.size();
        long long z = (r - l + 1) - p;

        // water filling: raise z zeros and p positive counts together
        long long level = 0, used = 0, rem = 0, L = 0, eligible = 0;
        long long active = z;
        int i = 0;
        if (active == 0) {
            level = a[0];
            while (i < p && a[i] == level) { active++; i++; }
        }
        while (true) {
            if (i < p) {
                long long h = a[i];
                long long need = (h - level) * active;
                if (used + need <= m) {
                    used += need;
                    level = h;
                    while (i < p && a[i] == h) { active++; i++; }
                    continue;
                }
                long long rest = m - used;
                L = level + rest / active;
                rem = rest % active;
                eligible = z + i;
                break;
            } else {
                long long rest = m - used;
                L = level + rest / active;
                rem = rest % active;
                eligible = z + i;
                break;
            }
        }
        for (int j = i; j < p; j++) prod = prod * fact[a[j]] % MOD;
        prod = prod * modpow(fact[(int)L], eligible - rem) % MOD;
        if (rem > 0) prod = prod * modpow(fact[(int)L + 1], rem) % MOD;
        numer[t] = fact[n + (int)m];
        den[t] = prod;
    }
    // batch modular inverses
    vector<long long> pref(T + 1);
    pref[0] = 1;
    for (int t = 0; t < T; t++) pref[t + 1] = pref[t] * den[t] % MOD;
    long long invAll = modpow(pref[T], MOD - 2);
    vector<long long> ans(T);
    for (int t = T - 1; t >= 0; t--) {
        long long invDen = invAll * pref[t] % MOD;
        invAll = invAll * den[t] % MOD;
        ans[t] = numer[t] * invDen % MOD;
    }
    // output
    string out;
    out.reserve((size_t)T * 11);
    char buf[32];
    for (int t = 0; t < T; t++) {
        long long v = ans[t];
        char *q = buf;
        if (v == 0) *q++ = '0';
        else { char tmp[24]; int tl = 0; while (v > 0) { tmp[tl++] = char('0' + v % 10); v /= 10; } while (tl > 0) *q++ = tmp[--tl]; }
        *q++ = '\n';
        out.append(buf, (int)(q - buf));
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
