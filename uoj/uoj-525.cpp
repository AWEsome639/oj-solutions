// UOJ #525 【美团杯2020】平行四边形
// 构造：n+1 = p 为质数时，取 p 的一个原根 g，令
//     P_i = (i, g^{i-1} mod p),  i = 1..n (n = p-1)
// 即 Welch 构造 W1（Costas 阵）。
// 合法性：x 是 1..n 的排列；y 是 g^0..g^{n-1} mod p，因 g 原根而恰为 1..p-1 的排列。
// 若存在两对点同位移（即等长且平行），设行差同为 h：
//     g^{i-1}(g^h-1) ≡ g^{j-1}(g^h-1) (mod p)  =>  g^{i-1} ≡ g^{j-1}  =>  i ≡ j (mod p-1)
// 1<=i,j<=p-1 => i=j，矛盾。故不存在平行四边形（含退化的三点共线等距）。
// 题面保证 n+1 为质数，故 -1 分支不可达，仅作防御。
#include <cstdio>
#include <vector>

static bool is_prime(int x) {
    if (x < 2) return false;
    for (int d = 2; (long long)d * d <= x; ++d)
        if (x % d == 0) return false;
    return true;
}

static int primitive_root(int p) {
    std::vector<int> q;              // p-1 的互异素因子
    int m = p - 1;
    for (int d = 2; (long long)d * d <= m; ++d)
        if (m % d == 0) {
            q.push_back(d);
            while (m % d == 0) m /= d;
        }
    if (m > 1) q.push_back(m);
    for (int g = 2; g < p; ++g) {
        bool ok = true;
        for (size_t k = 0; k < q.size() && ok; ++k) {
            long long e = (p - 1) / q[k], b = g % p, r = 1;
            while (e) {
                if (e & 1) r = r * b % p;
                b = b * b % p;
                e >>= 1;
            }
            if (r == 1) ok = false;   // 阶不足 p-1
        }
        if (ok) return g;
    }
    return -1;
}

int main() {
    int t;
    if (scanf("%d", &t) != 1) return 0;
    static char buf[1 << 16];
    while (t--) {
        int n;
        if (scanf("%d", &n) != 1) return 0;
        int p = n + 1;
        if (n < 1 || !is_prime(p)) { puts("-1"); continue; }
        int g = primitive_root(p);
        if (g < 0) { puts("-1"); continue; }
        long long cur = 1;                       // g^{i-1} mod p
        int len = 0;
        for (int i = 1; i <= n; ++i) {
            len += snprintf(buf + len, sizeof(buf) - len, "%d %lld\n", i, cur);
            cur = cur * g % p;
            if (len > (int)sizeof(buf) - 64) { fwrite(buf, 1, len, stdout); len = 0; }
        }
        if (len) fwrite(buf, 1, len, stdout);
    }
    fflush(stdout);
    return 0;
}
