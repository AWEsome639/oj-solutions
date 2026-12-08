// LOJ 10143 「一本通 4.6 例 1」营业额统计 (HNOI 2002)
// 题意：对第 i 个数 a_i，f_i = min_{j<i} |a_i - a_j|，f_1 = a_1，求 sum f_i。
// 做法：std::multiset 维护已出现过的营业额，插到有序集合里找前驱/后继取最近，累加。
// 数据：n < 2^15, |a_i| <= 1e6；集合里 int 足够，答案用 long long 累加。
#include <cstdio>
#include <algorithm>
#include <set>

static const int BUFSZ = 1 << 16;
static char ibuf[BUFSZ];
static int ipos = 0, ilen = 0;

static inline int gc() {
    if (ipos == ilen) {
        ilen = (int)fread(ibuf, 1, BUFSZ, stdin);
        ipos = 0;
        if (ilen <= 0) return EOF;
    }
    return ibuf[ipos++];
}

static inline bool readInt(int &x) {
    int c = gc();
    while (c != EOF && (c < '0' || c > '9') && c != '-') c = gc();
    if (c == EOF) return false;
    bool neg = false;
    if (c == '-') { neg = true; c = gc(); }
    long long v = 0;
    while (c >= '0' && c <= '9') { v = v * 10 + (c - '0'); c = gc(); }
    x = (int)(neg ? -v : v);
    return true;
}

int main() {
    int n = 0;
    if (!readInt(n)) { printf("0\n"); return 0; }

    // 值域只有 2e6+1，用计数数组做前驱/后继也够快；这里用有序集合，O(n log n)
    std::multiset<int> s;
    long long sum = 0;
    for (int i = 0; i < n; i++) {
        int x = 0;
        if (!readInt(x)) break;
        if (s.empty()) {
            sum += x;                       // 第一天的最小波动值就是它本身
        } else {
            std::multiset<int>::iterator it = s.lower_bound(x);
            long long best = -1;
            if (it != s.end()) best = (long long)(*it) - x;
            if (it != s.begin()) {
                long long d = (long long)x - (long long)(*--it);
                if (best < 0 || d < best) best = d;
            }
            sum += best;
        }
        s.insert(x);
    }
    printf("%lld\n", sum);
    return 0;
}
