// UOJ #979 【UR #31】决战库尔斯克
// 传统 IO。读入多组数据，对每组求 max_{i!=j} max(a_i,a_j) % min(a_i,a_j)。
// 做法：排序去重 + gcd 整体约分；按“模数”从大到小扫描，
// 对模数 m 在数轴上按块 [k*m,(k+1)*m) 用二分取每块内最大元素并更新答案；
// 若 m <= 当前最优答案 ans，则之后所有更小模数都不可能改进（余数 < 模数），直接收尾。
// 额外上界：余数 < 较大元素/2 <= maxA/2，达到即整体停止。

#include <cstdio>
#include <cstring>
#include <algorithm>
#include <vector>
#include <string>

using namespace std;

static const int CH = 1 << 16;
static char ibuf[CH];
static int ilen = 0, ipos = 0;

static inline int gc() {
    if (ipos == ilen) {
        ilen = (int)fread(ibuf, 1, CH, stdin);
        ipos = 0;
        if (ilen <= 0) return EOF;
    }
    return (unsigned char)ibuf[ipos++];
}

static inline long long readll() {
    int c = gc();
    while (c != '-' && (c < '0' || c > '9')) {
        if (c == EOF) return 0;
        c = gc();
    }
    bool neg = false;
    if (c == '-') { neg = true; c = gc(); }
    long long x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    return neg ? -x : x;
}

static inline long long gcdll(long long a, long long b) {
    while (b) { long long t = a % b; a = b; b = t; }
    return a;
}

int main() {
    int T = (int)readll();
    vector<long long> v;
    string out;
    out.reserve(1 << 22);
    char numbuf[24];

    while (T-- > 0) {
        int n = (int)readll();
        if (n < 2) {                       // 理论上不会出现，保险
            for (int i = 0; i < n; i++) (void)readll();
            out += "0\n";
            continue;
        }
        v.resize(n);
        for (int i = 0; i < n; i++) v[i] = readll();
        sort(v.begin(), v.end());
        v.erase(unique(v.begin(), v.end()), v.end());
        int k = (int)v.size();

        long long g = 0;
        for (int i = 0; i < k; i++) g = gcdll(g, v[i]);
        if (g > 1) {
            for (int i = 0; i < k; i++) v[i] /= g;
        }

        long long ans = 0;
        if (k >= 2) {
            long long maxA = v[k - 1];
            long long lim = (maxA - 1) / 2;   // 余数 < 较大元素/2 <= maxA/2
            for (int i = k - 1; i >= 0; i--) {
                long long m = v[i];
                if (m <= ans) break;          // 更小模数余数 < 模数 <= ans，不可能改进
                const long long *beg = v.data();
                const long long *endp = beg + k;
                const long long *p = upper_bound(beg, endp, m);   // x > m 的第一个位置
                while (p != endp) {
                    long long x = *p;
                    long long kb = x / m;                          // 所在块编号
                    long long bEnd = (kb + 1) * m;                 // <= x + m <= 2e18，不溢出
                    const long long *q = lower_bound(p, endp, bEnd) - 1;  // 该块内最大元素
                    long long r = *q - kb * m;
                    if (r > ans) ans = r;
                    if (ans >= lim) break;
                    p = q + 1;
                }
                if (ans >= lim) break;
            }
            ans *= g;
        }

        int len = 0;
        if (ans == 0) {
            numbuf[len++] = '0';
        } else {
            char tmp[24];
            int t = 0;
            while (ans > 0) { tmp[t++] = (char)('0' + (int)(ans % 10)); ans /= 10; }
            while (t > 0) numbuf[len++] = tmp[--t];
        }
        numbuf[len++] = '\n';
        out.append(numbuf, numbuf + len);
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
