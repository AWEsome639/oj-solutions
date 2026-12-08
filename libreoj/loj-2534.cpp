// LOJ 2534 「CQOI2018」异或序列
// 前缀异或 p[0]=0, p[i]=a_1^...^a_i；区间 [l,r] 内异或和为 k 的子序列数
// = 在 p[l-1..r] 中有序对 x<y 满足 p[x]^p[y]=k 的个数。
// 莫队维护 cnt[] 与当前对数 cur：加入 v 时 cur += cnt[v^k]，再 cnt[v]++；
// 删除 v 时 cnt[v]--，再 cur -= cnt[v^k]。值域 < 2^17。
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static const int LIM = 1 << 17;

static char ibuf[1 << 24];
static size_t ipos = 0, ilen = 0;
static inline int gc() {
    if (ipos == ilen) {
        ilen = fread(ibuf, 1, sizeof(ibuf), stdin);
        ipos = 0;
        if (ilen == 0) return -1;
    }
    return ibuf[ipos++];
}
static inline bool readInt(int &out) {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9')) c = gc();
    if (c == -1) return false;
    int v = 0;
    while (c >= '0' && c <= '9') { v = v * 10 + (c - '0'); c = gc(); }
    out = v;
    return true;
}

static int cntArr[LIM];

int main() {
    int n, m, k;
    if (!readInt(n) || !readInt(m) || !readInt(k)) return 0;
    vector<int> p(n + 1, 0);
    for (int i = 1; i <= n; i++) { int v; readInt(v); p[i] = p[i - 1] ^ v; }
    vector<int> ql(m), qr(m), qid(m), ord(m);
    for (int i = 0; i < m; i++) {
        readInt(ql[i]); readInt(qr[i]);
        ql[i] = ql[i] - 1;  // 前缀下标范围 [l-1, r]
        qid[i] = i;
    }
    int blockSize = max(1, (int)(n / max(1.0, sqrt((double)max(1, m)))));
    for (int i = 0; i < m; i++) ord[i] = i;
    sort(ord.begin(), ord.end(), [&](int x, int y) {
        int bx = ql[x] / blockSize, by = ql[y] / blockSize;
        if (bx != by) return bx < by;
        // 奇偶交替，减少 r 指针回扫
        return (bx & 1) ? (qr[x] > qr[y]) : (qr[x] < qr[y]);
    });
    int *cnt = cntArr;
    vector<ll> ans(m, 0);
    long long cur = 0;
    int L = 0, R = -1;  // 当前覆盖 p[L..R]
    for (int idx : ord) {
        int l = ql[idx], r = qr[idx];
        while (R < r) { int v = p[++R]; cur += cnt[v ^ k]; cnt[v]++; }
        while (L > l) { int v = p[--L]; cur += cnt[v ^ k]; cnt[v]++; }
        while (R > r) { int v = p[R--]; cnt[v]--; cur -= cnt[v ^ k]; }
        while (L < l) { int v = p[L++]; cnt[v]--; cur -= cnt[v ^ k]; }
        ans[idx] = cur;
    }
    string out;
    out.reserve((size_t)m * 12);
    char buf[32];
    for (int i = 0; i < m; i++) {
        int len = snprintf(buf, sizeof(buf), "%lld\n", ans[i]);
        out.append(buf, len);
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
