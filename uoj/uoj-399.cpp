// UOJ #399 【CTSC2018】假面
// 概率 DP: 每个单位维护剩余 HP 分布; 结界查询用"存活生成多项式" (1-s)+s*x 的系数,
// 对每个目标做一次多项式除以一次因式 (O(k)), 得到"去掉该目标后恰好 t 个存活"的概率.
#include <cstdio>
#include <cstring>

static const int MOD = 998244353;

// ---------- fast input ----------
static char ibuf[1 << 16];
static int ilen = 0, ipos = 0;

static inline int gc() {
    if (ipos == ilen) {
        ilen = (int)fread(ibuf, 1, sizeof(ibuf), stdin);
        ipos = 0;
        if (ilen <= 0) return -1;
    }
    return (unsigned char)ibuf[ipos++];
}

static inline int readInt() {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9')) c = gc();
    long long x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    return (int)x;
}

// ---------- fast output ----------
static char obuf[1 << 16];
static int opos = 0;

static inline void flushOut() { if (opos) { fwrite(obuf, 1, opos, stdout); opos = 0; } }
static inline void wc(char c) { if (opos == (int)sizeof(obuf)) flushOut(); obuf[opos++] = c; }
static void writeInt(int x) {
    if (x == 0) { wc('0'); return; }
    char t[12];
    int l = 0;
    while (x) { t[l++] = (char)('0' + x % 10); x /= 10; }
    while (l) wc(t[--l]);
}

static int modpow(long long a, long long e) {
    long long r = 1; a %= MOD;
    while (e > 0) { if (e & 1) r = r * a % MOD; a = a * a % MOD; e >>= 1; }
    return (int)r;
}

int main() {
    int n = readInt();
    if (n <= 0) { return 0; }

    static int m[205];
    static int f[205][105];       // f[i][j] = P(单位 i 剩余 j 点生命), j = 0 表示已死亡
    static int inv[210];
    inv[1] = 1;
    for (int i = 2; i < 210; ++i)
        inv[i] = (int)((long long)(MOD - MOD / i) * inv[MOD % i] % MOD);

    for (int i = 1; i <= n; ++i) {
        m[i] = readInt();
        f[i][m[i]] = 1;
    }

    int Q = readInt();
    static int ids[205], s[205], poly[205];

    for (int qi = 0; qi < Q; ++qi) {
        int op = readInt();
        if (op == 0) {
            int id = readInt(), u = readInt(), v = readInt();
            int p = (int)((long long)u * modpow(v, MOD - 2) % MOD);
            int nq = (MOD + 1 - p) % MOD;   // 1 - p
            int *F = f[id];
            int last = m[id];
            for (int j = 0; j <= last; ++j) {
                long long val;
                if (j == 0) {
                    val = F[0];                                  // 死亡单位不再变化
                    if (last >= 1) val += (long long)p * F[1] % MOD;
                } else {
                    val = (long long)nq * F[j] % MOD;
                    if (j + 1 <= last) val += (long long)p * F[j + 1] % MOD;
                }
                F[j] = (int)(val % MOD);
            }
        } else {
            int k = readInt();
            for (int t = 0; t < k; ++t) ids[t] = readInt();
            for (int t = 0; t < k; ++t) s[t] = (MOD + 1 - f[ids[t]][0]) % MOD;

            poly[0] = 1;
            int deg = 0;
            for (int t = 0; t < k; ++t) {
                int a = (MOD + 1 - s[t]) % MOD, b = s[t];
                poly[deg + 1] = (int)((long long)poly[deg] * b % MOD);
                for (int j = deg; j >= 1; --j)
                    poly[j] = (int)(((long long)poly[j] * a + (long long)poly[j - 1] * b) % MOD);
                poly[0] = (int)((long long)poly[0] * a % MOD);
                ++deg;
            }

            for (int t = 0; t < k; ++t) {
                int ans;
                if (s[t] == 0) {
                    ans = 0;
                } else {
                    int a = (MOD + 1 - s[t]) % MOD;
                    int invb = modpow(s[t], MOD - 2);
                    long long acc = 0, cur = 0;   // cur = q_{t2}
                    for (int t2 = k; t2 >= 1; --t2) {
                        long long num = (poly[t2] - cur * a) % MOD;
                        if (num < 0) num += MOD;
                        long long qt = num * invb % MOD;      // q_{t2-1}
                        acc += qt * inv[t2] % MOD;            // 除以存活总数 t2 (t+1)
                        cur = qt;
                    }
                    acc %= MOD;
                    ans = (int)((long long)s[t] * acc % MOD);
                }
                if (t) wc(' ');
                writeInt(ans);
            }
            wc('\n');
        }
    }

    for (int i = 1; i <= n; ++i) {
        long long e = 0;
        for (int j = 1; j <= m[i]; ++j) e += (long long)j * f[i][j] % MOD;
        if (i > 1) wc(' ');
        writeInt((int)(e % MOD));
    }
    wc('\n');
    flushOut();
    return 0;
}
