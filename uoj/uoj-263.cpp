// UOJ #263 【NOIP2016】组合数问题
// 标准输入/输出, 非交互, 无 SPJ
// 求 sum_{i=0..n} sum_{j=0..min(i,m)} [ k | C(i,j) ]  (对每组询问)
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>
#include <algorithm>

static const int MAXC = 2000;  // 题面 n,m <= 2000

// 快速输入
static std::vector<char> ibuf;
static size_t ipos = 0, ilen = 0;

static inline int gc() {
    if (ipos == ilen) {
        ilen = fread(ibuf.data(), 1, ibuf.size(), stdin);
        ipos = 0;
        if (ilen == 0) return -1;
    }
    return (unsigned char)ibuf[ipos++];
}

static inline bool readInt(int &out) {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9') && c != '-') c = gc();
    if (c == -1) return false;
    bool neg = false;
    if (c == '-') { neg = true; c = gc(); }
    long long v = 0;
    while (c >= '0' && c <= '9') { v = v * 10 + (c - '0'); c = gc(); }
    out = (int)(neg ? -v : v);
    return true;
}

int main() {
    ibuf.resize(1 << 16);
    int t = 0, k = 0;
    if (!readInt(t) || !readInt(k)) return 0;
    if (t <= 0) return 0;

    std::vector<int> qn(t), qm(t);
    int need = 0;
    for (int i = 0; i < t; ++i) {
        readInt(qn[i]);
        readInt(qm[i]);
        if (qn[i] > need) need = qn[i];
    }
    if (need > MAXC) need = MAXC;  // 防御: 超出题面范围则截断
    if (need < 0) need = 0;

    // Pascal 三角 mod k, 只需知道是否为 0; 与二维前缀和合并为一层递推
    // S[i][j] = sum_{a<=i, b<=j, b<=a} [k | C(a,b)]
    const int W = need + 1;
    std::vector<int> cur(W, 0), prev(W, 0);  // C(i,*) 的 mod k 值
    // S 用 (need+1) 行滚动不便于二维前缀, 直接用扁平数组存前缀和
    std::vector<int> S((size_t)W * W, 0);

    cur[0] = 1 % k;
    for (int i = 0; i <= need; ++i) {
        if (i > 0) {
            prev[0] = 1 % k;
            prev[i] = 1 % k;
            for (int j = 1; j < i; ++j) {
                int v = cur[j - 1] + cur[j];
                if (v >= k) v -= k;
                prev[j] = v;
            }
            cur.swap(prev);
        }
        // 本行前缀 (含左侧缺失列视为 0)
        int rowAcc = 0;
        int *Srow = &S[(size_t)i * W];
        const int *Sprev = (i > 0) ? &S[(size_t)(i - 1) * W] : nullptr;
        for (int j = 0; j <= need; ++j) {
            int add = (j <= i && cur[j] == 0) ? 1 : 0;
            rowAcc += add;
            int up = Sprev ? Sprev[j] : 0;
            Srow[j] = up + rowAcc;   // = 上一行同列前缀 + 本行到 j 的累加
        }
    }

    // 输出
    std::vector<char> obuf;
    obuf.reserve(1 << 16);
    for (int i = 0; i < t; ++i) {
        int n = qn[i], m = qm[i];
        if (n < 0) n = 0;
        if (n > need) n = need;
        int mn = (m < n) ? m : n;
        if (mn < 0) mn = 0;
        int ans = S[(size_t)n * W + mn];
        char tmp[16];
        int len = 0;
        if (ans == 0) tmp[len++] = '0';
        while (ans > 0) { tmp[len++] = (char)('0' + ans % 10); ans /= 10; }
        while (len > 0) obuf.push_back(tmp[--len]);
        obuf.push_back('\n');
        if (obuf.size() >= (1 << 15)) {
            fwrite(obuf.data(), 1, obuf.size(), stdout);
            obuf.clear();
        }
    }
    if (!obuf.empty()) fwrite(obuf.data(), 1, obuf.size(), stdout);
    return 0;
}
