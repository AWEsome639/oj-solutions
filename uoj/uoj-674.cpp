// UOJ #674 【NOI2021】路径交点
// 答案 = det(A_1 A_2 ... A_{k-1}) mod 998244353
#include <cstdio>
#include <cstdlib>
#include <vector>
#include <algorithm>

static const int MOD = 998244353;

static char ibuf[1 << 22];
static size_t ipos = 0, ilen = 0;
static inline int gc() {
    if (ipos == ilen) {
        ilen = fread(ibuf, 1, sizeof(ibuf), stdin);
        ipos = 0;
        if (ilen == 0) return -1;
    }
    return (int)(unsigned char)ibuf[ipos++];
}
static inline int readInt() {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9')) c = gc();
    int x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    return x;
}

static int modpow(long long a, long long e) {
    long long r = 1;
    a %= MOD;
    while (e > 0) {
        if (e & 1) r = r * a % MOD;
        a = a * a % MOD;
        e >>= 1;
    }
    return (int)r;
}

// m is n*n row-major, destroyed
static int determinant(std::vector<int> &m, int n) {
    long long det = 1;
    for (int c = 0; c < n; ++c) {
        int p = -1;
        for (int r = c; r < n; ++r)
            if (m[(size_t)r * n + c]) { p = r; break; }
        if (p < 0) return 0;
        if (p != c) {
            for (int j = 0; j < n; ++j) std::swap(m[(size_t)p * n + j], m[(size_t)c * n + j]);
            det = (MOD - det) % MOD;
        }
        int piv = m[(size_t)c * n + c];
        det = det * piv % MOD;
        int inv = modpow(piv, MOD - 2);
        for (int r = c + 1; r < n; ++r) {
            int mu = m[(size_t)r * n + c];
            if (!mu) continue;
            int f = (int)((long long)mu * inv % MOD);
            int *rr = m.data() + (size_t)r * n;
            const int *cr = m.data() + (size_t)c * n;
            for (int j = c; j < n; ++j) {
                int v = rr[j] - (int)((long long)f * cr[j] % MOD);
                if (v < 0) v += MOD;
                rr[j] = v;
            }
        }
    }
    return (int)det;
}

int main() {
    int T = readInt();
    while (T-- > 0) {
        int k = readInt();
        std::vector<int> n((size_t)k);
        for (int i = 0; i < k; ++i) n[i] = readInt();
        std::vector<int> m((size_t)(k > 1 ? k - 1 : 1));
        for (int i = 0; i + 1 < k; ++i) m[i] = readInt();

        int n1 = n[0];
        int W = n[1];
        std::vector<int> cur((size_t)n1 * W, 0);
        for (int i = 0; i < m[0]; ++i) {
            int u = readInt() - 1, v = readInt() - 1;
            cur[(size_t)u * W + v] = 1;   // 无重边
        }
        for (int g = 1; g + 1 < k; ++g) {
            int W2 = n[g + 1];
            std::vector<int> eu((size_t)m[g]), ev((size_t)m[g]);
            std::vector<int> deg((size_t)W + 1, 0);
            for (int i = 0; i < m[g]; ++i) {
                int u = readInt() - 1, v = readInt() - 1;
                eu[i] = u; ev[i] = v;
                deg[u]++;
            }
            std::vector<int> start((size_t)W + 1, 0);
            for (int i = 0; i < W; ++i) start[i + 1] = start[i] + deg[i];
            std::vector<int> tgt((size_t)m[g]);
            std::vector<int> pos(start.begin(), start.end() - 1);
            for (int i = 0; i < m[g]; ++i) tgt[pos[eu[i]]++] = ev[i];

            std::vector<int> res((size_t)n1 * W2, 0);
            for (int i = 0; i < n1; ++i) {
                const int *row = cur.data() + (size_t)i * W;
                int *orow = res.data() + (size_t)i * W2;
                for (int u = 0; u < W; ++u) {
                    int c = row[u];
                    if (!c) continue;
                    for (int p = start[u]; p < start[u + 1]; ++p) {
                        int v = tgt[p];
                        int t = orow[v] + c;   // < 2*MOD < 2^31, no overflow
                        if (t >= MOD) t -= MOD;
                        orow[v] = t;
                    }
                }
            }
            cur.swap(res);
            W = W2;
        }
        printf("%d\n", determinant(cur, n1));
    }
    return 0;
}
