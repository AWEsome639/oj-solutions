#include <cstdio>
#include <cstddef>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;

static const int MOD = 998244353;
static const int K = 14;
static const int MS = 1 << K;

namespace io {
static const int SZ = 1 << 22;
static char buf[SZ];
static int pos = 0, len = 0;
inline int gc() {
    if (pos == len) {
        len = (int)fread(buf, 1, SZ, stdin);
        pos = 0;
        if (len <= 0) return -1;
    }
    return buf[pos++];
}
inline bool readInt(int &x) {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9')) c = gc();
    if (c == -1) return false;
    x = 0;
    while (c >= '0' && c <= '9') {
        x = x * 10 + (c - '0');
        c = gc();
    }
    return true;
}
} // namespace io

int main() {
    int n;
    if (!io::readInt(n)) return 0;
    vector<int> freq(2001, 0);
    for (int i = 0; i < n; ++i) {
        int x;
        io::readInt(x);
        ++freq[x];
    }

    static const int smallPrimes[K] = {2,  3,  5,  7,  11, 13, 17,
                                       19, 23, 29, 31, 37, 41, 43};
    static int smallId[2001];
    for (int i = 0; i <= 2000; ++i) smallId[i] = -1;
    for (int i = 0; i < K; ++i) smallId[smallPrimes[i]] = i;

    int m;
    io::readInt(m);
    struct Query {
        int mask;
        vector<int> ids;
    };
    vector<Query> queries(m);
    static bool needed[2001];
    for (int i = 0; i <= 2000; ++i) needed[i] = false;

    for (int i = 0; i < m; ++i) {
        int c;
        io::readInt(c);
        int mask = 0;
        vector<int> large;
        large.reserve(c);
        for (int j = 0; j < c; ++j) {
            int p;
            io::readInt(p);
            if (p <= 2000 && smallId[p] >= 0) {
                mask |= 1 << smallId[p];
            } else {
                large.push_back(p);
            }
        }
        sort(large.begin(), large.end());
        large.erase(unique(large.begin(), large.end()), large.end());
        queries[i].mask = mask;
        queries[i].ids = large; // temporarily store primes
        for (int p : large) needed[p] = true;
    }

    // needed large primes -> compact ids
    vector<int> qlist;
    static int qid[2001];
    for (int p = 0; p <= 2000; ++p) qid[p] = -1;
    for (int p = 45; p <= 2000; ++p) {
        if (needed[p]) {
            qid[p] = (int)qlist.size();
            qlist.push_back(p);
        }
    }
    for (int i = 0; i < m; ++i) {
        for (int &p : queries[i].ids) p = qid[p];
    }

    // identical queries share one computation
    vector<int> dup(m, -1);
    for (int i = 0; i < m; ++i) {
        for (int j = 0; j < i; ++j) {
            if (dup[j] == -1 && queries[j].mask == queries[i].mask &&
                queries[j].ids == queries[i].ids) {
                dup[i] = j;
                break;
            }
        }
    }

    // smallest prime factor
    static int spf[2001];
    for (int i = 0; i <= 2000; ++i) spf[i] = i;
    for (int i = 2; i * i <= 2000; ++i) {
        if (spf[i] == i) {
            for (int j = i * i; j <= 2000; j += i)
                if (spf[j] == j) spf[j] = i;
        }
    }

    // cnt[q][mask]: cards whose large prime is q (or none) and small mask is subset of mask
    vector<vector<int>> cnt(qlist.size(), vector<int>(MS, 0));
    vector<int> orMask(qlist.size(), 0);
    vector<int> total(MS, 0);

    for (int v = 1; v <= 2000; ++v) {
        if (freq[v] == 0) continue;
        int t = v, smask = 0, large = 0;
        while (t > 1) {
            int p = spf[t];
            while (t % p == 0) t /= p;
            if (smallId[p] >= 0)
                smask |= 1 << smallId[p];
            else
                large = p;
        }
        total[smask] += freq[v];
        if (large != 0 && qid[large] >= 0) {
            int id = qid[large];
            cnt[id][smask] += freq[v];
            orMask[id] |= smask;
        }
    }

    // subset zeta transform: f[mask] = sum_{sub subset mask} f[sub]
    for (int b = 0; b < K; ++b) {
        int bit = 1 << b;
        for (int mask = 0; mask < MS; ++mask) {
            if (mask & bit) total[mask] += total[mask ^ bit];
        }
    }
    for (size_t qi = 0; qi < qlist.size(); ++qi) {
        vector<int> &f = cnt[qi];
        for (int b = 0; b < K; ++b) {
            int bit = 1 << b;
            for (int mask = 0; mask < MS; ++mask) {
                if (mask & bit) f[mask] += f[mask ^ bit];
            }
        }
    }

    vector<int> pow2(n + 1), invpow2(n + 1);
    const int inv2 = (MOD + 1) / 2;
    pow2[0] = 1;
    invpow2[0] = 1;
    for (int i = 1; i <= n; ++i) {
        pow2[i] = (int)((long long)pow2[i - 1] * 2 % MOD);
        invpow2[i] = (int)((long long)invpow2[i - 1] * inv2 % MOD);
    }

    static int pc[MS];
    for (int mask = 1; mask < MS; ++mask) pc[mask] = pc[mask >> 1] + (mask & 1);

    string out;
    out.reserve((size_t)m * 11);
    char tmp[16];
    vector<int> answer(m, 0);
    vector<int> var;
    for (int i = 0; i < m; ++i) {
        if (dup[i] != -1) {
            answer[i] = answer[dup[i]];
        } else {
        const int mask = queries[i].mask;
        const int C = (MS - 1) ^ mask;
        long long constProd = 1;
        var.clear();
        for (int id : queries[i].ids) {
            if ((orMask[id] & mask) == 0) {
                // this group's masks are all inside C, its factor is constant
                int c = cnt[id][C];
                constProd = constProd * (1 - invpow2[c] + MOD) % MOD;
                if (constProd == 0) break;
            } else {
                var.push_back(id);
            }
        }
        long long ans = 0;
        if (constProd != 0) {
            int T = mask;
            while (true) {
                int A = C | T;
                long long z = (long long)pow2[total[A]] * constProd % MOD;
                for (int id : var) {
                    int c = cnt[id][A];
                    // factor = (2^c - 1) / 2^c = 1 - 2^{-c}
                    z = z * (1 - invpow2[c] + MOD) % MOD;
                    if (z == 0) break;
                }
                int S = mask ^ T;
                if (pc[S] & 1)
                    ans -= z;
                else
                    ans += z;
                if (T == 0) break;
                T = (T - 1) & mask;
            }
        }
        ans %= MOD;
        if (ans < 0) ans += MOD;
        answer[i] = (int)ans;
        }
        int v = answer[i];
        int len = 0;
        if (v == 0) {
            tmp[len++] = '0';
        } else {
            char rev[16];
            int rl = 0;
            while (v > 0) {
                rev[rl++] = (char)('0' + v % 10);
                v /= 10;
            }
            while (rl > 0) tmp[len++] = rev[--rl];
        }
        tmp[len++] = '\n';
        out.append(tmp, len);
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
