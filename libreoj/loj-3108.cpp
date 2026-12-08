// LibreOJ #3108 「TJOI2019」甲苯先生和大中锋的字符串
// 题意：统计每个本质不同子串的出现次数；取出现次数恰为 k 的子串，按长度分组，
//       输出「出现 k 次的本质不同子串个数」最多的那个长度，并列取最长；没有则 -1。
//
// 做法：后缀自动机（SAM）+ 差分。
//   SAM 的一个状态 v 对应一类 endpos 相同的子串：它们恰是 v 的最长串的后缀，
//   长度区间为 ( len[link[v]], len[v] ]，且全部子串的出现次数都等于 |endpos(v)| = occ[v]。
//   （证明：SAM 中同一状态内的串互为后缀、长度连续，且任意两串 endpos 相同；
//     不同状态对应不同长度的串，故「状态 v × 区间内每个长度」与本质不同子串一一对应。）
//   于是对每个 occ[v] == k 的状态，把长度区间 [len[link[v]]+1, len[v]] 上的计数 +1，
//   用差分数组累加，再前缀和扫一遍取最大值（长度升序 + ">=" 更新即并列取最长）。
//   若没有任何状态 occ == k，则全部计数为 0，输出 -1。
//
// 复杂度：每组 O(n) 时间、O(n·σ) 内存，σ = 该串不同字符数（合法输入为小写字母，σ ≤ 26）。
// 全局 O(Σn)。

#include <bits/stdc++.h>
using namespace std;

static const int MAXN = 100000 + 5;
static const int MAXS = 2 * MAXN + 5;  // 状态数 ≤ 2n

static int slen[MAXS];   // 状态最长串长度
static int slink[MAXS];  // 后缀链接
static int occ[MAXS];    // |endpos|，即该状态所有子串的出现次数
static int snxt[MAXS * 26];  // 转移，按每组实际字符数 m 作为行宽平铺
static int ord_[MAXS];       // 按 slen 升序排好的状态（计数排序）
static int buck[MAXN + 5];
static int df[MAXN + 5];  // 长度维差分

static char ibuf[1 << 16];
static int ipos = 0, ilen = 0;

static inline int gc() {
    if (ipos == ilen) {
        ilen = (int)fread(ibuf, 1, sizeof(ibuf), stdin);
        ipos = 0;
        if (ilen <= 0) return -1;
    }
    return (unsigned char)ibuf[ipos++];
}

static inline bool readToken(string &s) {
    int c = gc();
    while (c != -1 && (c == ' ' || c == '\n' || c == '\r' || c == '\t')) c = gc();
    if (c == -1) return false;
    s.clear();
    while (c != -1 && c != ' ' && c != '\n' && c != '\r' && c != '\t') {
        s.push_back((char)c);
        c = gc();
    }
    return true;
}

static inline int readInt() {
    int c = gc();
    while (c != -1 && (c == ' ' || c == '\n' || c == '\r' || c == '\t')) c = gc();
    int x = 0;
    while (c >= '0' && c <= '9') {
        x = x * 10 + (c - '0');
        c = gc();
    }
    return x;
}

int main() {
    string s, out;
    out.reserve(1 << 12);

    int T = readInt();
    for (int tc = 0; tc < T; ++tc) {
        if (!readToken(s)) break;
        int k = readInt();
        int n = (int)s.size();

        // 任何子串出现次数 ≤ n；k > n 时必然不存在（精确判定，不是 clamp）
        if (k > n) {
            out += "-1\n";
            continue;
        }

        // 字符压缩：只按本串实际出现的字符建表，σ ≤ 26（题面保证小写字母）
        int mp[256];
        memset(mp, -1, sizeof(mp));
        int sigma = 0;
        for (int i = 0; i < n; ++i) {
            unsigned char c = (unsigned char)s[i];
            if (mp[c] < 0) mp[c] = sigma++;
        }
        int W = sigma;  // 行宽
        size_t rowBytes = sizeof(int) * (size_t)W;

        int sz = 1, last = 0;  // 0 号是根
        slen[0] = 0;
        slink[0] = -1;
        occ[0] = 0;
        memset(snxt, 0, rowBytes);  // 清根这一行

        for (int i = 0; i < n; ++i) {
            int c = mp[(unsigned char)s[i]];
            int cur = sz++;
            slen[cur] = slen[last] + 1;
            occ[cur] = 1;
            slink[cur] = -1;
            memset(snxt + (size_t)cur * W, 0, rowBytes);
            int p = last;
            while (p != -1 && snxt[(size_t)p * W + c] == 0) {
                snxt[(size_t)p * W + c] = cur;
                p = slink[p];
            }
            if (p == -1) {
                slink[cur] = 0;
            } else {
                int q = snxt[(size_t)p * W + c];
                if (slen[p] + 1 == slen[q]) {
                    slink[cur] = q;
                } else {
                    int clone = sz++;
                    slen[clone] = slen[p] + 1;
                    slink[clone] = slink[q];
                    occ[clone] = 0;
                    memcpy(snxt + (size_t)clone * W, snxt + (size_t)q * W, rowBytes);
                    while (p != -1 && snxt[(size_t)p * W + c] == q) {
                        snxt[(size_t)p * W + c] = clone;
                        p = slink[p];
                    }
                    slink[q] = clone;
                    slink[cur] = clone;
                }
            }
            last = cur;
        }

        // 按 slen 计数排序
        for (int i = 0; i <= n; ++i) buck[i] = 0;
        for (int v = 1; v < sz; ++v) ++buck[slen[v]];
        for (int i = 1; i <= n; ++i) buck[i] += buck[i - 1];
        for (int v = sz - 1; v >= 1; --v) ord_[--buck[slen[v]]] = v;

        // 长链先算，把出现次数推给后缀链接指向的状态
        for (int i = sz - 2; i >= 0; --i) {
            int v = ord_[i];
            occ[slink[v]] += occ[v];
        }

        // 区间 +1 的差分：状态 v 覆盖长度 (slen[slink[v]], slen[v]]
        for (int i = 0; i <= n + 1; ++i) df[i] = 0;
        for (int v = 1; v < sz; ++v) {
            if (occ[v] == k) {
                ++df[slen[slink[v]] + 1];
                --df[slen[v] + 1];
            }
        }

        int curSum = 0, bestVal = 0, bestLen = -1;
        for (int L = 1; L <= n; ++L) {
            curSum += df[L];
            if (curSum >= bestVal) {  // ">=" 使并列时保留更长长度
                bestVal = curSum;
                bestLen = L;
            }
        }
        if (bestVal == 0) out += "-1\n";
        else {
            out += to_string(bestLen);
            out += '\n';
        }
    }

    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
