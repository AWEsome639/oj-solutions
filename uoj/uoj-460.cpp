// UOJ #460 新年的拯救计划
// m = floor(n/2)：m 个两两不共边的生成树（Walecki 分解）。
//   n=2k  : K_{2k} 分解为 k 条 Hamilton 路 P_i
//   n=2k+1: K_{2k+1} 分解为 k 条 Hamilton 圈，每条去掉一条边即生成树
#include <cstdio>
#include <cstdlib>

static char obuf[1 << 20];
static size_t opos = 0;

static inline void oflush() {
    if (opos) { fwrite(obuf, 1, opos, stdout); opos = 0; }
}
static inline void ochk(size_t k) {
    if (opos + k > sizeof(obuf)) oflush();
}
static inline void oint(int x) {
    ochk(16);
    char t[16];
    int k = 0;
    if (x == 0) t[k++] = '0';
    while (x > 0) { t[k++] = (char)('0' + x % 10); x /= 10; }
    while (k > 0) obuf[opos++] = t[--k];
}
static inline void och(char c) { ochk(1); obuf[opos++] = c; }

int main() {
    int n = 0;
    if (scanf("%d", &n) != 1) return 0;
    int k = n / 2;              // m
    oint(k);
    och('\n');
    if (n % 2 == 0) {
        // 顶点 0..n-1，P_i: p_{2m}=i-m, p_{2m+1}=i+m+1 (mod n)
        for (int i = 0; i < k; i++) {
            int prev = 0;
            for (int j = 0; j < n; j++) {
                int p = (j & 1) ? (i + (j + 1) / 2) : (i - j / 2);
                p %= n; if (p < 0) p += n;
                if (j > 0) { oint(prev + 1); och(' '); oint(p + 1); och(' '); }
                prev = p;
            }
            och('\n');
        }
    } else {
        // 无穷远点 = 顶点 1；圈上顶点 r in Z_{n-1} 记为 r+2
        int R = n - 1;
        for (int i = 0; i < k; i++) {
            int prev = 1;
            for (int j = 0; j < R; j++) {
                int p = (j & 1) ? (i + (j + 1) / 2) : (i - j / 2);
                p %= R; if (p < 0) p += R;
                int v = p + 2;
                oint(prev); och(' '); oint(v); och(' ');
                prev = v;
            }
            och('\n');
        }
    }
    oflush();
    return 0;
}
