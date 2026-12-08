// UOJ #777  【NOIP2022】种花
// 统计 C 形 / F 形种花方案数，对 998244353 取模。
// 复杂度 O(nm)，每列独立维护"竖条上方各起始行的横向自由度之和"。

#include <cstdio>
#include <cstdlib>

namespace io {
static const int BUFSZ = 1 << 23;
static char *buf = 0;
static int pos = 0, len = 0;

inline int gc() {
    if (pos == len) {
        if (buf == 0) buf = (char *)malloc(BUFSZ);
        len = (int)fread(buf, 1, BUFSZ, stdin);
        pos = 0;
        if (len <= 0) return -1;
    }
    return (unsigned char)buf[pos++];
}

inline int readInt() {
    int c = gc();
    while (c >= 0 && c != '-' && (c < '0' || c > '9')) c = gc();
    int sign = 1;
    if (c == '-') { sign = -1; c = gc(); }
    int x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    return x * sign;
}

// 读入长度恰为 m 的 01 串（跳过前导空白）
inline void readBits(char *s, int m) {
    int c = gc();
    while (c >= 0 && c != '0' && c != '1') c = gc();
    if (m <= 0) return;
    s[0] = (char)c;
    for (int j = 1; j < m; ++j) s[j] = (char)gc();
}
} // namespace io

static const int MAXN = 1005;
static const long long MOD = 998244353LL;

static char grid[MAXN][MAXN];
static int D[MAXN][MAXN]; // 从 (i,j) 向下连续非土坑个数（含自身）
static int A[MAXN];       // 当前列：竖条上端各起始行横向自由度(s=R-1)之和（行 <= i-2）
static int prevss[MAXN];  // 上一行的 s
static int curss[MAXN];   // 当前行的 s

int main() {
    int T = io::readInt();
    int id = io::readInt();
    (void)id;

    for (int tc = 0; tc < T; ++tc) {
        int n = io::readInt(), m = io::readInt();
        int c = io::readInt(), f = io::readInt();
        for (int i = 0; i < n; ++i) io::readBits(grid[i], m);

        // 向下连续长度
        for (int j = 0; j < m; ++j) {
            int run = 0;
            for (int i = n - 1; i >= 0; --i) {
                if (grid[i][j] == '0') { ++run; D[i][j] = run; }
                else { run = 0; D[i][j] = 0; }
            }
        }

        long long vc = 0, vf = 0;
        for (int j = 0; j < m; ++j) { A[j] = 0; prevss[j] = 0; }

        for (int i = 0; i < n; ++i) {
            const char *row = grid[i];
            int run = 0;
            for (int j = m - 1; j >= 0; --j) {
                if (row[j] == '0') { ++run; curss[j] = run - 1; }
                else { run = 0; curss[j] = 0; }
            }
            for (int j = 0; j < m; ++j) {
                if (row[j] == '0') {
                    int ss = curss[j];
                    if (ss > 0) {
                        int S = A[j];
                        if (S > 0) {
                            vc += (long long)ss * S % MOD;
                            if (f) {
                                int dd = D[i][j] - 1; // 向下可延伸的 x3 个数
                                if (dd > 0) vf += (long long)ss * dd % MOD * S % MOD;
                            }
                        }
                    }
                    A[j] += prevss[j];
                } else {
                    A[j] = 0;
                }
                prevss[j] = curss[j];
            }
        }

        long long rc = c ? (vc % MOD) : 0LL;
        long long rf = f ? (vf % MOD) : 0LL;
        printf("%lld %lld\n", rc, rf);
    }
    return 0;
}
