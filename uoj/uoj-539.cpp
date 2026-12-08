// UOJ #539 【统一省选2020】冰火战士
// 标准 IO（附件只有 .in/.ans，无 .h + grader.cpp）
//
// 设场地温度为 T：
//   A(T) = 冰系中 x <= T 的能量和（能参赛）
//   B(T) = 火系中 x >= T 的能量和（能参赛）
// 双方每回合消耗相同能量，直到某方队列空 => 总消耗 = 2 * min(A(T), B(T))。
// A 单调不降，B 单调不增 => min 单峰，取交叉点。
//
// 记坐标压缩后 v[1..m]，pA(i)=prefixA(i)，sB(i)=totalFire-prefixB(i-1)。
// i0 = max{ i : pA(i) <= sB(i) }，全局最优 = max(h(i0), h(i0+1))。
// 用 gap 判定：G(g)=pA(g)+pB(g) 单调，gmax = max{ g : G(g) <= totalFire }，
// 可证 i0 ∈ {gmax, gmax+1}（因为 G(g)<=T <=> pA(g)<=sB(g+1)）。
// 最优温度 = max{ i : sB(i) >= V }（V 为全局最优值），用 BIT 二分定位。
// 复杂度 O((Q + m) log m)，BIT x3。

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <algorithm>

namespace {

const int MAXN = 2000005;

char ibuf[1 << 20];
size_t ipos = 0, ilen = 0;

inline int gc() {
    if (ipos == ilen) {
        ilen = fread(ibuf, 1, sizeof(ibuf), stdin);
        ipos = 0;
        if (ilen == 0) return -1;
    }
    return (unsigned char)ibuf[ipos++];
}

inline bool readInt(int &out) {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9') && c != '-') c = gc();
    if (c == -1) return false;
    bool neg = false;
    if (c == '-') { neg = true; c = gc(); }
    int v = 0;
    while (c >= '0' && c <= '9') { v = v * 10 + (c - '0'); c = gc(); }
    out = neg ? -v : v;
    return true;
}

char obuf[1 << 16];
int olen = 0;
inline void flushOut() { if (olen) { fwrite(obuf, 1, olen, stdout); olen = 0; } }
inline void putChar(char c) { if (olen == (int)sizeof(obuf)) flushOut(); obuf[olen++] = c; }
inline void putLL(long long v) {
    char t[24]; int n = 0;
    if (v == 0) t[n++] = '0';
    while (v > 0) { t[n++] = (char)('0' + (int)(v % 10)); v /= 10; }
    while (n) putChar(t[--n]);
}
inline void putPeace() { putChar('P'); putChar('e'); putChar('a'); putChar('c'); putChar('e'); putChar('\n'); }

unsigned char opTyp[MAXN];  // 0 = 撤回, 1 = 冰系报名, 2 = 火系报名
int opX[MAXN];              // 报名时为压缩后坐标(1-based)，撤回时不用
int opY[MAXN];
int opK[MAXN];              // 撤回指向的操作下标(0-based)
int xs[MAXN];

int m = 0;
long long bitA[MAXN], bitB[MAXN], bitC[MAXN];
int Ain[MAXN], Bin[MAXN];   // 每个坐标点上的冰/火能量（供 O(1) 相邻递推）

// 同时更新两个 BIT（索引序列相同，合并循环省一半访存）
inline void upd2(long long *b1, long long *b2, int i, long long v) {
    for (; i <= m; i += i & -i) { b1[i] += v; b2[i] += v; }
}
// 同时查 A、B 前缀和（索引序列相同）
inline void qry2(int i, long long &sa, long long &sb) {
    sa = 0; sb = 0;
    for (; i > 0; i -= i & -i) { sa += bitA[i]; sb += bitB[i]; }
}
// 最大的 pos in [0, m] 使 prefix(pos) <= K
inline int findLast(const long long *b, long long K) {
    int pos = 0, step = 1;
    while ((step << 1) <= m) step <<= 1;
    long long cur = 0;
    for (; step; step >>= 1) {
        int np = pos + step;
        if (np <= m && cur + b[np] <= K) { pos = np; cur += b[np]; }
    }
    return pos;
}

}  // namespace

int main() {
    int Q;
    if (!readInt(Q) || Q <= 0) return 0;
    int nx = 0;
    for (int i = 0; i < Q; i++) {
        int type; readInt(type);
        if (type == 1) {
            int t, x, y;
            readInt(t); readInt(x); readInt(y);
            opTyp[i] = (unsigned char)(t == 0 ? 1 : 2);
            opX[i] = x; opY[i] = y;
            xs[nx++] = x;
        } else {
            int k; readInt(k);
            opTyp[i] = 0;
            opK[i] = k - 1;
        }
    }
    std::sort(xs, xs + nx);
    m = (int)(std::unique(xs, xs + nx) - xs);
    for (int i = 0; i < Q; i++)
        if (opTyp[i] != 0)
            opX[i] = (int)(std::lower_bound(xs, xs + m, opX[i]) - xs) + 1;

    long long totA = 0, totB = 0;
    for (int i = 0; i < Q; i++) {
        unsigned char ty = opTyp[i];
        int idx, y;
        if (ty == 0) {
            int k = opK[i];
            unsigned char kt = opTyp[k];
            idx = opX[k]; y = opY[k];
            if (kt == 1) { Ain[idx] -= y; upd2(bitA, bitC, idx, -(long long)y); totA -= y; }
            else         { Bin[idx] -= y; upd2(bitB, bitC, idx, -(long long)y); totB -= y; }
        } else {
            idx = opX[i]; y = opY[i];
            if (ty == 1) { Ain[idx] += y; upd2(bitA, bitC, idx, y); totA += y; }
            else         { Bin[idx] += y; upd2(bitB, bitC, idx, y); totB += y; }
        }
        if (totA == 0 || totB == 0) { putPeace(); continue; }

        // gmax = max{ g : prefixA(g)+prefixB(g) <= totalFire }
        int g = findLast(bitC, totB);
        long long V = 0, pA = 0, pBc = 0;
        qry2(g, pA, pBc);   // pA = prefixA(g), pBc = prefixB(g)
        for (int c = g; c <= g + 2 && c <= m; c++) {
            if (c >= 1) {
                long long bb = totB - (pBc - Bin[c]);   // 火系 x>=v[c] 的能量和
                long long h = pA < bb ? pA : bb;
                if (h > V) V = h;
            }
            if (c + 1 <= m) { pA += Ain[c + 1]; pBc += Bin[c + 1]; }
        }
        if (V == 0) { putPeace(); continue; }
        int j = findLast(bitB, totB - V) + 1;   // 最大 i 使 sB(i) >= V
        putLL(xs[j - 1]); putChar(' '); putLL(2 * V); putChar('\n');
    }
    flushOut();
    return 0;
}
