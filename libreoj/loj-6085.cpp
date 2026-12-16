#include <bits/stdc++.h>
using namespace std;

// 6085 「美团 CodeM 资格赛」优惠券
// 每个已知记录对同一个人产生“交替约束”：
//   首次出现是 O  -> 需要在它之前有一个 '?' 当 I x
//   相邻两条已知记录同为 I 或同为 O -> 需要在两者之间有一个 '?' 作为反向操作
// '?' 是共享资源，每个需求是一个区间 (l, r)，按右端点 r 递增到达；
// 贪心：为当前需求选 (l, r) 内最靠左的未用 '?'。找不到则该行是首个错误。
// 未用的 '?' 一律当作新人进门，永远合法。
// 实现：离线把所有 '?' 位置放进“下一个可用位置”并查集，查询/删除 O(alpha(m))。

static const int MAXM = 500000 + 5;
static char op[MAXM];
static int xv[MAXM];
static int par[MAXM];
static char lastOp[100005];
static int lastPos[100005];

inline int findp(int x) {
    int r = x;
    while (par[r] != r) r = par[r];
    while (par[x] != r) { int y = par[x]; par[x] = r; x = y; }
    return r;
}

static char rbuf[1 << 20];
static size_t rpos = 0, rlen = 0;
inline int gc() {
    if (rpos == rlen) {
        rlen = fread(rbuf, 1, sizeof(rbuf), stdin);
        rpos = 0;
        if (rlen == 0) return -1;
    }
    return (unsigned char)rbuf[rpos++];
}
inline int readInt() {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9')) c = gc();
    int x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    return x;
}
inline char readOp() {
    int c = gc();
    while (c != -1 && c != '?' && c != 'I' && c != 'O') c = gc();
    return (char)c;
}

int main() {
    int m = readInt();
    if (m <= 0) { printf("-1\n"); return 0; }
    for (int i = 1; i <= m; ++i) {
        char c = readOp();
        op[i] = c;
        if (c == '?') xv[i] = 0;
        else xv[i] = readInt();
    }
    par[m + 1] = m + 1;
    for (int i = m; i >= 1; --i) {
        if (op[i] == '?') par[i] = i;
        else par[i] = par[i + 1];
    }
    int bad = -1;
    for (int i = 1; i <= m; ++i) {
        if (op[i] == '?') continue;
        int x = xv[i];
        int l = -1;
        if (lastPos[x] == 0) {
            if (op[i] == 'O') l = 0;
        } else if (lastOp[x] == op[i]) {
            l = lastPos[x];
        }
        if (l >= 0) {
            int p = (l + 1 <= m) ? findp(l + 1) : (m + 1);
            if (p >= i) { bad = i; break; }
            // 用掉位置 p 的 '?'
            par[p] = findp(p + 1);
        }
        lastOp[x] = op[i];
        lastPos[x] = i;
    }
    printf("%d\n", bad);
    return 0;
}
