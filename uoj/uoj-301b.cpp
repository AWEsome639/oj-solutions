// UOJ #301 / 【CTSC2017】最长上升子序列
// 模型：答案(m,k) = 形如 lambda 的杨表前 k 行长度之和（Greene 定理）
//   = 在 B[1..m] 中取不超过 k 个"弱下降子序列"能覆盖的最大元素个数
// 只维护前 R=250 行（sqrt(50000)）：
//   k <= R  -> T1 前 k 行长度和（树状数组）
//   k >  R  -> m - (行号 > k 的格子数)，行号>k 的格子只可能落在前 R 列
//              = m - sum_{i<=R} max(0, lambda'_i - k)，lambda' 取 T2 前 R 行长度
#include <cstdio>
#include <cstdlib>
#include <vector>
#include <algorithm>
#include <functional>

using namespace std;

static const int R = 224;   // (R+1)^2 > 50000 => 行号>R 的格子列号必 <= R

static int n, q;
// T1: 行弱不增（= 对 -b 做标准 RSK）。插入 x：找本行第一个严格小于 x 的位置
static vector<int> rowA[R + 2];
// T2: 行严格递增（对偶 RSK）。插入 x：找本行第一个 >= x 的位置；形状 = T1 的转置
static vector<int> rowB[R + 2];
static int fwA[R + 2], fwB[R + 2];

static inline void fwAdd(int *fw, int i) {
    for (; i <= R; i += i & -i) ++fw[i];
}
static inline int fwSum(const int *fw, int i) {
    int s = 0;
    for (; i > 0; i -= i & -i) s += fw[i];
    return s;
}

static int D1 = 0; // T1 实际需要的深度 = 询问中最大的 k<=R
static inline void insertA(int v) {  // 行弱不增
    for (int j = 1; j <= D1; ++j) {
        vector<int> &r = rowA[j];
        int lo = 0, hi = (int)r.size();
        const int *d = r.data();
        while (lo < hi) { int mid = (lo + hi) >> 1; if (d[mid] < v) hi = mid; else lo = mid + 1; }
        int p = lo;
        if (p == (int)r.size()) { r.push_back(v); fwAdd(fwA, j); return; }
        int old = r[p];
        r[p] = v;
        v = old;
    }
}

static inline void insertB(int v) {  // 行严格递增（对偶插入，第一个 >= x）
    for (int j = 1; j <= R; ++j) {
        vector<int> &r = rowB[j];
        int lo = 0, hi = (int)r.size();
        const int *d = r.data();
        while (lo < hi) { int mid = (lo + hi) >> 1; if (d[mid] >= v) hi = mid; else lo = mid + 1; }
        int p = lo;
        if (p == (int)r.size()) { r.push_back(v); fwAdd(fwB, j); return; }
        int old = r[p];
        r[p] = v;
        v = old;
    }
}

// ---- 快速 IO ----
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
static inline int readInt() {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9') && c != '-') c = gc();
    if (c == -1) abort();
    int s = 1;
    if (c == '-') { s = -1; c = gc(); }
    int x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    return x * s;
}

static char obuf[1 << 16];
static int opos = 0;
static inline void flushOut() { fwrite(obuf, 1, opos, stdout); opos = 0; }
static inline void writeInt(int x) {
    if (opos > (1 << 16) - 16) flushOut();
    if (x == 0) { obuf[opos++] = '0'; return; }
    char tmp[16];
    int t = 0;
    while (x > 0) { tmp[t++] = (char)('0' + x % 10); x /= 10; }
    while (t > 0) obuf[opos++] = tmp[--t];
}
static inline void writeCh(char c) { if (opos >= (1 << 16)) flushOut(); obuf[opos++] = c; }

int main() {
    n = readInt();
    q = readInt();
    if (n < 1 || n > 50000) abort();
    if (q < 1 || q > 200000) abort();
    static int b[50005];
    for (int i = 1; i <= n; ++i) {
        b[i] = readInt();
        if (b[i] < 1 || b[i] > 50000) abort();
    }
    // 询问按 m 挂链
    static int qhead[50005], qnext[200005], qk[200005], qans[200005];
    for (int i = 0; i <= n; ++i) qhead[i] = -1;
    for (int i = 0; i < q; ++i) {
        int m = readInt(), k = readInt();
        if (m < 1 || m > n) abort();
        if (k < 1 || k > m) abort();
        qk[i] = k;
        qnext[i] = qhead[m];
        qhead[m] = i;
    }
    int needT2 = 0;
    for (int i = 0; i < q; ++i) {
        if (qk[i] > R) needT2 = 1;
        else if (qk[i] > D1) D1 = qk[i];
    }
    for (int m = 1; m <= n; ++m) {
        if (D1) insertA(b[m]);
        if (needT2) insertB(b[m]);
        for (int idx = qhead[m]; idx != -1; idx = qnext[idx]) {
            int k = qk[idx], res;
            if (k <= R) {
                res = fwSum(fwA, k);
            } else {
                int lo = 1, hi = R + 1;
                while (lo < hi) {  // 第一个长度 <= k 的行
                    int mid = (lo + hi) >> 1;
                    if ((int)rowB[mid].size() > k) lo = mid + 1; else hi = mid;
                }
                int j0 = lo - 1;
                res = m - (fwSum(fwB, j0) - j0 * k);
            }
            if (res < 0 || res > m) abort();
            qans[idx] = res;
        }
    }
    for (int i = 0; i < q; ++i) { writeInt(qans[i]); writeCh('\n'); }
    flushOut();
    return 0;
}
