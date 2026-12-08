// UOJ #922 【NOIP2024】遗失的赋值
// 标准输出题（非交互、非 SPJ）：每组输出方案数 mod 1e9+7
//
// 做法：一元限制固定的位置排序去重（同一位置 d 矛盾 => 0）。
// 相邻固定点之间互相独立：
//   * 首个固定点之前 / 末个固定点之后：每条约束两端都是自由位置，各 v^2 种
//   * 相邻固定点 p<q，t=q-p 条约束：A(t) = 左端已定、右端已定的合法 (a,b) 对数
//     A(1) = v^2-v+1；A(t) = v*A(t-1) + (v-1)*v^(2t-1)
//     => A(t) = v^(2t) - v^t + v^(t-1) = v^(t-1) * (v^(t+1) - v + 1)
#include <cstdio>
#include <cstdlib>
#include <algorithm>
#include <vector>
#include <utility>

static const long long MOD = 1000000007LL;

static long long qpow(long long b, long long e) {
    b %= MOD;
    if (b < 0) b += MOD;
    long long r = 1;
    while (e > 0) {
        if (e & 1LL) r = r * b % MOD;
        b = b * b % MOD;
        e >>= 1;
    }
    return r;
}

static const int BUFSZ = 1 << 16;
static char ibuf[BUFSZ];
static int ipos = 0, ilen = 0;

static int readInt() {
    int c;
    while (true) {
        if (ipos == ilen) {
            ilen = (int)fread(ibuf, 1, BUFSZ, stdin);
            ipos = 0;
            if (ilen <= 0) return -1;
        }
        c = (unsigned char)ibuf[ipos++];
        if (c != ' ' && c != '\n' && c != '\r' && c != '\t') break;
    }
    long long x = 0;
    while (c >= '0' && c <= '9') {
        x = x * 10 + (c - '0');
        if (ipos == ilen) {
            ilen = (int)fread(ibuf, 1, BUFSZ, stdin);
            ipos = 0;
            if (ilen <= 0) { c = -1; break; }
        }
        c = (unsigned char)ibuf[ipos++];
    }
    return (int)x;
}

int main() {
    int T = readInt();
    if (T <= 0) return 0;
    std::vector<std::pair<long long, long long> > a;
    std::vector<std::pair<long long, long long> > f;
    char obuf[64];
    while (T--) {
        long long n, v;
        int m;
        n = readInt();
        m = readInt();
        v = readInt();
        a.clear();
        a.reserve((size_t)m);
        for (int i = 0; i < m; i++) {
            long long c = readInt();
            long long d = readInt();
            a.push_back(std::make_pair(c, d));
        }
        std::sort(a.begin(), a.end());

        f.clear();
        f.reserve(a.size());
        bool ok = true;
        for (int i = 0; i < m; ) {
            int j = i;
            long long d = a[(size_t)i].second;
            while (j < m && a[(size_t)j].first == a[(size_t)i].first) {
                if (a[(size_t)j].second != d) ok = false;
                j++;
            }
            f.push_back(a[(size_t)i]);
            i = j;
        }
        if (!ok) { fputs("0\n", stdout); continue; }

        long long ans = 1;
        long long first = f.front().first;
        long long last = f.back().first;
        ans = ans * qpow(v, 2LL * (first - 1LL)) % MOD;   // 前缀
        ans = ans * qpow(v, 2LL * (n - last)) % MOD;      // 后缀
        long long v2 = v % MOD * (v % MOD) % MOD;
        for (int i = 0; i + 1 < (int)f.size() && ans != 0; i++) {
            long long t = f[(size_t)(i + 1)].first - f[(size_t)i].first;
            long long p1 = qpow(v, t - 1LL);              // v^(t-1)
            long long inner = (p1 * v2 % MOD - v % MOD + 1) % MOD;  // v^(t+1)-v+1
            inner = (inner % MOD + MOD) % MOD;
            ans = ans * p1 % MOD * inner % MOD;
        }
        int len = snprintf(obuf, sizeof(obuf), "%lld\n", ans % MOD);
        fwrite(obuf, 1, (size_t)len, stdout);
    }
    return 0;
}
