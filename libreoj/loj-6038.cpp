// LibreOJ #6038 「雅礼集训 2017 Day5」远行
// 做法：LCT（动态树，只 link 不 cut）求树上两点距离 + 并查集维护每个连通块的直径端点
//
// 两个核心引理（自证）：
// 引理 1：树 T 的直径端点为 A,B，则对任意点 x，max_y dist(x,y) = max(dist(x,A), dist(x,B))。
//   证：设 dist(x,y) 最大。若路径 x-y 与直径 A-B 相交于 z，则
//       dist(x,y) = dist(x,z)+dist(z,y) <= max(dist(x,A),dist(x,B))（否则可构造更长直径，
//       因 dist(z,y) <= max(dist(z,A),dist(z,B))，且 z 在 A-B 上 ⇒ 到 A/B 的较大者加 dist(x,z)
//       等于到其中一个直径端点的距离）。若不相交，取路径 x-y 上离 A-B 最近的点 z，
//       同理可得矛盾。故最远点必为 A 或 B。
//   推论（答案）：查询 u 时，答案为 max(dist(u,A), dist(u,B))，A,B 为其连通块直径端点。
// 引理 2：树 T1(直径 a1,b1)、T2(直径 a2,b2) 用一条边连成 T，则 T 的直径端点属于 {a1,b1,a2,b2}。
//   证：T 中任一路径要么完全在 T1（长度 <= d1），要么完全在 T2（<= d2），要么跨过连接边 u-v。
//       跨过的路径长 dist(x,u)+1+dist(v,y)，其中 x∈T1、y∈T2。由引理 1，
//       dist(x,u) <= max(dist(a1,u),dist(b1,u))，dist(v,y) <= max(dist(v,a2),dist(v,b2))；
//       两最大值可独立取到，故跨边最长路 = max_{p∈{a1,b1}, q∈{a2,b2}} dist(p,q)。
//       三种情况合起来 ⇒ 新直径端点在 4 个候选点中。
//
// 复杂度：每次合并最多 4 次 LCT 距离查询，每次询问 2 次；LCT 单次 O(log N) 均摊。
//   总 O((N + Q) log N)，空间 O(N)。
//
// 注意：type=1 时输入被 lastAns 加密，必须在线回答，故不能离线 LCA，只能 LCT。
#include <bits/stdc++.h>
using namespace std;

namespace {

const int MAXN = 300010;

// ---------------- 快速输入 ----------------
struct FastIn {
    static const int SZ = 1 << 22;
    int pos = 0, len = 0;
    char buf[SZ];
    inline int getChar() {
        if (pos == len) {
            len = (int)fread(buf, 1, SZ, stdin);
            pos = 0;
            if (len <= 0) return -1;
        }
        return (unsigned char)buf[pos++];
    }
    inline int readInt() {
        int c = getChar();
        while (c != -1 && (c < '0' || c > '9')) c = getChar();
        int x = 0;
        while (c >= '0' && c <= '9') {
            x = x * 10 + (c - '0');
            c = getChar();
        }
        return x;
    }
};

// ---------------- 快速输出 ----------------
struct FastOut {
    static const int SZ = 1 << 22;
    int pos = 0;
    char buf[SZ];
    ~FastOut() { flush(); }
    inline void flush() {
        if (pos > 0) { fwrite(buf, 1, (size_t)pos, stdout); pos = 0; }
    }
    inline void pushChar(char c) {
        if (pos == SZ) flush();
        buf[pos++] = c;
    }
    inline void writeInt(int x) {
        if (x == 0) { pushChar('0'); pushChar('\n'); return; }
        char t[12];
        int n = 0;
        while (x > 0) { t[n++] = (char)('0' + x % 10); x /= 10; }
        while (n > 0) pushChar(t[--n]);
        pushChar('\n');
    }
};

// ---------------- Link-Cut Tree（只 link，不 cut） ----------------
int ch[MAXN][2], fa[MAXN], sz[MAXN];
bool rev[MAXN];

// 节点 0 是空哨兵，必须视为根，否则 splay/access 会在 fa=0 上死循环
inline bool isRoot(int x) { return x == 0 || (ch[fa[x]][0] != x && ch[fa[x]][1] != x); }
inline void pushUp(int x) { sz[x] = sz[ch[x][0]] + sz[ch[x][1]] + 1; }
inline void applyRev(int x) {
    if (x == 0) return;                    // 空指针（节点 0）不受反转标记影响
    swap(ch[x][0], ch[x][1]);
    rev[x] = !rev[x];
}
inline void pushDown(int x) {
    if (rev[x]) {
        applyRev(ch[x][0]);
        applyRev(ch[x][1]);
        rev[x] = false;
    }
}

void rotate(int x) {
    int y = fa[x], z = fa[y];
    int k = (ch[y][1] == x);               // x 是 y 的右儿子则 k=1
    int w = ch[x][k ^ 1];
    if (!isRoot(y)) ch[z][ch[z][1] == y] = x;
    fa[x] = z;
    ch[x][k ^ 1] = y;
    fa[y] = x;
    ch[y][k] = w;
    if (w) fa[w] = y;
    pushUp(y);
    pushUp(x);
}

void splay(int x) {
    if (x == 0) return;
    static int stk[MAXN];
    int top = 0;
    int y = x;
    stk[top++] = y;
    while (!isRoot(y)) { y = fa[y]; stk[top++] = y; }
    while (top > 0) pushDown(stk[--top]);
    while (!isRoot(x)) {
        int y2 = fa[x], z2 = fa[y2];
        if (!isRoot(y2)) {
            if ((ch[y2][1] == x) == (ch[z2][1] == y2)) rotate(y2);
            else rotate(x);
        }
        rotate(x);
    }
}

void access(int x) {
    if (x == 0) return;
    int y = 0;
    for (int t = x; t != 0; t = fa[t]) {
        splay(t);
        ch[t][1] = y;                      // 旧的实儿子退化为虚儿子（fa 仍是 t，即路径父亲）
        pushUp(t);
        y = t;
    }
    splay(x);
}

inline void makeRoot(int x) { access(x); applyRev(x); }

// 保证 x,y 当前不连通
inline void linkEdge(int x, int y) { makeRoot(x); fa[x] = y; }

// 树上两点距离（边数）；x==y 时为 0
inline int treeDist(int x, int y) {
    if (x == 0 || y == 0) return 0;   // 题面保证解密后 1<=u,v<=N，仅作 UB 防护
    if (x == y) return 0;
    makeRoot(x);
    access(y);
    return sz[y] - 1;
}

// ---------------- 并查集 + 每块直径 ----------------
int uf[MAXN], ucnt[MAXN], diaA[MAXN], diaB[MAXN], diaLen[MAXN];

int findRoot(int x) {
    while (uf[x] != x) {
        uf[x] = uf[uf[x]];                 // 路径压缩（迭代，避免递归栈）
        x = uf[x];
    }
    return x;
}

}  // namespace

static FastIn in;
static FastOut out;

int main() {

    int type = in.readInt();
    int n = in.readInt();
    int q = in.readInt();

    for (int i = 1; i <= n; ++i) {
        ch[i][0] = ch[i][1] = 0;
        fa[i] = 0;
        sz[i] = 1;                         // 初始每个点是独立的 LCT 单节点树
        rev[i] = false;
        uf[i] = i;
        ucnt[i] = 1;
        diaA[i] = diaB[i] = i;
        diaLen[i] = 0;
    }

    int lastAns = 0;                       // 最多 n-1 <= 299999，int 足够；异或解密也用 int

    for (int qi = 0; qi < q; ++qi) {
        int t = in.readInt();
        if (t == 1) {
            int u = in.readInt(), v = in.readInt();
            if (type == 1) { u ^= lastAns; v ^= lastAns; }
            int ru = findRoot(u);
            int rv = findRoot(v);
            if (ru == rv) continue;        // 题面保证森林，此处仅作防御
            linkEdge(u, v);                // 先连通，才能求跨块距离
            int cand[4];
            cand[0] = diaA[ru]; cand[1] = diaB[ru];
            cand[2] = diaA[rv]; cand[3] = diaB[rv];
            int bestLen = diaLen[ru], bestA = diaA[ru], bestB = diaB[ru];
            if (diaLen[rv] > bestLen) {
                bestLen = diaLen[rv];
                bestA = diaA[rv];
                bestB = diaB[rv];
            }
            static const int pr[4][2] = {{0, 2}, {0, 3}, {1, 2}, {1, 3}};
            for (int i = 0; i < 4; ++i) {
                int d = treeDist(cand[pr[i][0]], cand[pr[i][1]]);
                if (d > bestLen) {
                    bestLen = d;
                    bestA = cand[pr[i][0]];
                    bestB = cand[pr[i][1]];
                }
            }
            if (ucnt[ru] < ucnt[rv]) swap(ru, rv);
            uf[rv] = ru;
            ucnt[ru] += ucnt[rv];
            diaA[ru] = bestA;
            diaB[ru] = bestB;
            diaLen[ru] = bestLen;
        } else {
            int u = in.readInt();
            if (type == 1) u ^= lastAns;
            int r = findRoot(u);
            int ans = treeDist(u, diaA[r]);
            int d2 = treeDist(u, diaB[r]);
            if (d2 > ans) ans = d2;
            out.writeInt(ans);
            lastAns = ans;
        }
    }
    out.flush();
    return 0;
}
