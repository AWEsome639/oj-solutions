#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long u64;
typedef unsigned int u32;
static const long long MOD = 98765431LL;
static inline u64 splitmix(u64 x) {
    x += 0x9e3779b97f4a7c15ULL;
    x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
    x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
    return x ^ (x >> 31);
}
struct HashSet {
    vector<u64> tab;
    size_t mask;
    HashSet(size_t cap) {
        size_t c = 1;
        while (c < cap) c <<= 1;
        tab.assign(c, 0);
        mask = c - 1;
    }
    bool insert(u64 x) {
        u64 key = x + 1;
        size_t i = (size_t)(splitmix(x) & mask);
        while (tab[i]) {
            if (tab[i] == key) return false;
            i = (i + 1) & mask;
        }
        tab[i] = key;
        return true;
    }
};
static long long modpow(long long a, long long e) {
    long long r = 1;
    while (e > 0) { if (e & 1) r = r * a % MOD; a = a * a % MOD; e >>= 1; }
    return r;
}
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    string out;
    while (T--) {
        int N, M;
        scanf("%d %d", &N, &M);
        int g1[10], g2[10];
        for (int i = 0; i < N; ++i) { int x; scanf("%d", &x); g1[i] = x - 1; }
        for (int i = 0; i < N; ++i) { int x; scanf("%d", &x); g2[i] = x - 1; }
        size_t fact = 1;
        for (int i = 2; i <= N; ++i) fact *= (size_t)i;
        HashSet seen(fact * 2 + 16);
        vector<u64> queue;
        queue.reserve(fact);
        u64 idcode = 0;
        for (int i = 0; i < N; ++i) idcode |= ((u64)i) << (4 * i);
        seen.insert(idcode);
        queue.push_back(idcode);
        long long pw[11];
        pw[0] = 1 % MOD;
        for (int i = 1; i <= N; ++i) pw[i] = pw[i - 1] * (M % MOD) % MOD;
        long long sum = 0;
        int perm[10], tmp[10];
        for (size_t qi = 0; qi < queue.size(); ++qi) {
            u64 code = queue[qi];
            for (int i = 0; i < N; ++i) perm[i] = (int)((code >> (4 * i)) & 15ULL);
            // cycle count of mapping i -> perm[i]
            bool vis[10] = {false};
            int cyc = 0;
            for (int i = 0; i < N; ++i) {
                if (!vis[i]) {
                    ++cyc;
                    int u = i;
                    while (!vis[u]) { vis[u] = true; u = perm[u]; }
                }
            }
            sum += pw[cyc];
            if (sum >= MOD) sum -= MOD;
            for (int which = 0; which < 2; ++which) {
                int *g = (which == 0 ? g1 : g2);
                u64 ncode = 0;
                for (int i = 0; i < N; ++i) ncode |= ((u64)perm[g[i]]) << (4 * i);
                if (seen.insert(ncode)) queue.push_back(ncode);
            }
        }
        long long sz = (long long)queue.size();
        long long inv = modpow(sz % MOD, MOD - 2);
        long long ans = (sum % MOD) * inv % MOD;
        out += to_string(ans);
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
