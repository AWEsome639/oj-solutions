// UOJ #383 【新男人八题】SignLocation
//
// 题意（逐字读题后的模型）：
//   n 个车站 x_1<...<x_n，选 k 个位置放标志（可不在车站上）。
//   对有序对 (i,j)：c(i,j) = 「第 i 个站 到 位于 i、j 之间的、离 i 最近的标志」的距离；
//   若 i、j 之间没有标志，则 c(i,j)=|x_i-x_j|。最小化 sum_{i!=j} c(i,j)。
//
// 关键推演（详见 uoj-383.md）：
//   1) 固定标志集合后，对 i<j：
//        c(i,j) = min(x_j-x_i, r_i),  r_i = x_i 右侧最近标志的距离（无则 inf）
//        c(j,i) = min(x_j-x_i, l_j),  l_j = x_j 左侧最近标志的距离（无则 inf）
//      于是总和 = sum_i [ R_i(r_i) + L_i(l_i) ]，
//        R_i(t)=sum_{j>i} min(x_j-x_i,t), L_i(t)=sum_{j<i} min(x_i-x_j,t)。
//      （上一版把「区间内有标志」当成 c(i,j)+c(j,i)=x_j-x_i，只有区间内标志唯一时才成立，
//        区间内 >=2 个不同标志时会多算 spread，所以样例（k=0/1，区间内最多一个标志）全过却全错。）
//   2) 单标志位置作变量时总和在每个「相邻车站区间」上是凹函数 => 最优可把标志全放到车站上。
//   3) 设 C(q)=sum_{j>q}(x_j-x_q), D(q)=sum_{j<q}(x_q-x_j)。标志放在车站 i_1<...<i_K 时
//        total = const - sum_{t=0..K} (i_{t+1}-i_t) * ( C(i_{t+1}) + D(i_t) ),
//        i_0=0, i_{K+1}=n+1, C(n+1)=D(0)=0, const = sum C + sum D（即 k=0 的答案）。
//   4) 链式 DP：dp[c][q] = 前 c 个标志、最后一个在 q 的最大扣减；转移
//        dp[c][q] = max_{p<q} dp[c-1][p] + (q-p)(C(q)+D(p)).
//      该权严格超模（inverse Monge），实测最优 p 关于 q 单调不减 => 分治优化 O(k n log n)。
#include <cstdio>
#include <cstring>
#include <algorithm>
using namespace std;
typedef long long ll;

static const int MAXN = 10005;
static const ll NEG = -(ll)4e18;

int n, K;
ll x[MAXN], Cv[MAXN], Dv[MAXN];
ll bufA[MAXN], bufB[MAXN];
ll *prevLayer = bufA, *curLayer = bufB;

static char ibuf[1 << 16];
static int ipos = 0, ilen = 0;
static inline int gc() {
    if (ipos == ilen) {
        ilen = (int)fread(ibuf, 1, sizeof(ibuf), stdin);
        ipos = 0;
        if (ilen <= 0) return -1;
    }
    return ibuf[ipos++];
}
static inline bool readInt(ll &out) {
    int c = gc();
    while (c != -1 && (c == ' ' || c == '\n' || c == '\r' || c == '\t')) c = gc();
    if (c == -1) return false;
    int sgn = 1;
    if (c == '-') { sgn = -1; c = gc(); }
    ll v = 0;
    while (c >= '0' && c <= '9') { v = v * 10 + (c - '0'); c = gc(); }
    out = v * sgn;
    return true;
}

// cur[q] = max_{p in [optl,min(optr,q-1)]} prev[p] + (q-p)*(Cv[q]+Dv[p])
static void dnc(int l, int r, int optl, int optr) {
    if (l > r) return;
    int mid = (l + r) >> 1;
    int hi = min(optr, mid - 1);
    if (optl < 1) optl = 1;
    ll bv = NEG;
    int bp = -1;
    for (int p = optl; p <= hi; p++) {
        ll v = prevLayer[p] + (ll)(mid - p) * (Cv[mid] + Dv[p]);
        if (v > bv) { bv = v; bp = p; }
    }
    curLayer[mid] = bv;
    if (bp < 0) {
        // 不可能出现（mid>=c 时区间非空），兜底避免递归跑飞
        dnc(l, mid - 1, optl, optr);
        dnc(mid + 1, r, optl, optr);
        return;
    }
    dnc(l, mid - 1, optl, bp);
    dnc(mid + 1, r, bp, optr);
}

int main() {
    ll nn, kk;
    while (readInt(nn)) {
        if (!readInt(kk)) break;
        n = (int)nn;
        if (n <= 0) break;
        K = (int)kk;
        if (K > n) K = n;
        if (K < 0) K = 0;
        for (int i = 1; i <= n; i++) readInt(x[i]);

        // Cv[q] = sum_{j>q} (x_j - x_q), Dv[q] = sum_{j<q} (x_q - x_j)
        ll suf = 0, pre = 0;
        for (int q = n; q >= 1; q--) {
            Cv[q] = suf - (ll)(n - q) * x[q];
            suf += x[q];
        }
        for (int q = 1; q <= n; q++) {
            Dv[q] = (ll)(q - 1) * x[q] - pre;
            pre += x[q];
        }
        ll base = 0;
        for (int q = 1; q <= n; q++) base += Cv[q] + Dv[q];

        if (K == 0) {
            printf("%lld\n", base);
            continue;
        }

        // 层 1：第一个标志在 q，扣减 q*Cv[q]（等价于 p=0, Dv[0]=0）
        for (int q = 0; q <= n; q++) prevLayer[q] = NEG;
        for (int q = 1; q <= n; q++) prevLayer[q] = (ll)q * Cv[q];

        for (int c = 2; c <= K; c++) {
            for (int q = 0; q <= n; q++) curLayer[q] = NEG;
            if (c <= n) dnc(c, n, c - 1, n);
            ll *tmp = prevLayer;
            prevLayer = curLayer;
            curLayer = tmp;
        }

        ll best = NEG;
        for (int q = K; q <= n; q++) {
            ll v = prevLayer[q] + (ll)(n + 1 - q) * Dv[q];
            if (v > best) best = v;
        }
        printf("%lld\n", base - best);
    }
    return 0;
}
