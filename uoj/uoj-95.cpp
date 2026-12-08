// UOJ #95 【集训队互测2015】胡策的数列
//
// 模型：25 a_i + 20 a_{i-1} = 12 a_{i-2} (i>1)。特征方程 25x^2 + 20x - 12 = 0，
// 判别式 400+1200=1600，根 x = (-20 +- 40)/50 = 2/5, -6/5。
// 通解 a_i = A*(2/5)^i + B*(-6/5)^i。若 B != 0，奇数项振幅随 i 指数增长必取负值，
// 与 a_i >= 0 对一切 i 成立矛盾 => B = 0，a_i = t*(2/5)^i（t = a_0）。
// 于是修改 [l,r] (参数 t,p) 后位置 j 的值 = t*q^{p+(j-l)}，q = 2/5：每段都是公比 q 的等比数列，
// 段首值为 C。区间和 = sum C_i*(1-q^{len_i})/(1-q)，只依赖 (C,len)，与绝对位置无关。
//
// 数据结构：隐式 treap 按位置维护“段”，节点 = 一段 (len, C)，子树存总长与总和。
// 区间赋值 = 两次 split 丢中间 + 建新段 merge；区间询问 = split 后读子树和再 merge。
// 段内切开时后半段首值 = C*q^{kk}，切/并都不改变总和。O(m log m)，n <= 1e9 不需展开。
#include <bits/stdc++.h>
using namespace std;

static const long long MOD = 1000000009LL;

static long long pw(long long b, long long e) {
    long long r = 1 % MOD; b %= MOD;
    while (e > 0) { if (e & 1) r = r * b % MOD; b = b * b % MOD; e >>= 1; }
    return r;
}

static int QMOD;    // q = 2/5 mod MOD
static int INV1MQ;  // 1/(1-q)

// 每次操作最多 2 次 split（各最多新建 2 个段）+ 1 个新段 = 5 个节点，m <= 1e5
static const int MAXN = 520005;

struct Node {
    int ch[2];
    unsigned pr;
    int len;   // 本段长度
    int C;     // 本段首值
    int own;   // 本段和
    int tl;    // 子树总长
    int sub;   // 子树总和
};
static Node nd[MAXN];
static int ncnt = 0;

static inline int segsum(int len, int C) {
    long long v = (1 - pw(QMOD, len)) % MOD;
    if (v < 0) v += MOD;
    return (int)((long long)C * v % MOD * INV1MQ % MOD);
}

static inline void pushup(int x) {
    int L = nd[x].ch[0], R = nd[x].ch[1];
    nd[x].tl = nd[L].tl + nd[x].len + nd[R].tl;
    nd[x].sub = (int)(((long long)nd[L].sub + nd[x].own + nd[R].sub) % MOD);
}

static int newnode(int len, int C) {
    if (ncnt + 1 >= MAXN) { fprintf(stderr, "NODE_OVERFLOW\n"); abort(); }
    int x = ++ncnt;
    nd[x].ch[0] = nd[x].ch[1] = 0;
    nd[x].pr = ((unsigned)rand() << 15) ^ (unsigned)rand();
    nd[x].len = len;
    nd[x].C = C;
    nd[x].own = segsum(len, C);
    nd[x].tl = len;
    nd[x].sub = nd[x].own;
    return x;
}

// 前 k 个位置 -> a，其余 -> b
static void split(int x, int k, int &a, int &b) {
    if (!x) { a = b = 0; return; }
    int L = nd[x].ch[0];
    if (nd[L].tl >= k) {
        int na, nb;
        split(L, k, na, nb);
        nd[x].ch[0] = nb;
        pushup(x);
        a = na; b = x;
    } else if (nd[L].tl + nd[x].len <= k) {
        int na, nb;
        split(nd[x].ch[1], k - nd[L].tl - nd[x].len, na, nb);
        nd[x].ch[1] = na;
        pushup(x);
        a = x; b = nb;
    } else {
        int kk = k - nd[L].tl;  // 1 <= kk <= len-1
        int y = newnode(kk, nd[x].C);
        int z = newnode(nd[x].len - kk, (int)((long long)nd[x].C * pw(QMOD, kk) % MOD));
        nd[y].ch[0] = L;
        nd[z].ch[1] = nd[x].ch[1];
        pushup(y);
        pushup(z);
        a = y; b = z;
    }
}

static int merge(int a, int b) {
    if (!a) return b;
    if (!b) return a;
    if (nd[a].pr > nd[b].pr) {
        nd[a].ch[1] = merge(nd[a].ch[1], b);
        pushup(a);
        return a;
    } else {
        nd[b].ch[0] = merge(a, nd[b].ch[0]);
        pushup(b);
        return b;
    }
}

int main() {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;
    QMOD = (int)(2LL * pw(5, MOD - 2) % MOD);
    long long omq = (1 - (long long)QMOD) % MOD;
    if (omq < 0) omq += MOD;
    INV1MQ = (int)pw(omq, MOD - 2);

    nd[0].tl = 0; nd[0].sub = 0; nd[0].own = 0; nd[0].len = 0; nd[0].C = 0;
    nd[0].ch[0] = nd[0].ch[1] = 0; nd[0].pr = 0;

    int root = newnode(n, 0);  // 初始全 0
    long long lastans = 0;

    for (int i = 0; i < m; i++) {
        int type;
        if (scanf("%d", &type) != 1) { fprintf(stderr, "BAD_INPUT\n"); abort(); }
        if (type == 1) {
            long long l_, r_, t, p;
            if (scanf("%lld %lld %lld %lld", &l_, &r_, &t, &p) != 4) { fprintf(stderr, "BAD_INPUT\n"); abort(); }
            long long l = l_ ^ lastans, r = r_ ^ lastans;
            if (!(1 <= l && l <= r && r <= (long long)n)) { fprintf(stderr, "BAD_LR\n"); abort(); }
            if (!(1 <= t && 1 <= p)) { fprintf(stderr, "BAD_TP\n"); abort(); }
            int a, bc, b, c;
            split(root, (int)(l - 1), a, bc);
            split(bc, (int)(r - l + 1), b, c);
            int nv = (int)((long long)(t % MOD) * pw(QMOD, p) % MOD);
            int y = newnode((int)(r - l + 1), nv);
            root = merge(a, merge(y, c));
            (void)b;
        } else if (type == 2) {
            long long l_, r_;
            if (scanf("%lld %lld", &l_, &r_) != 2) { fprintf(stderr, "BAD_INPUT\n"); abort(); }
            long long l = l_ ^ lastans, r = r_ ^ lastans;
            if (!(1 <= l && l <= r && r <= (long long)n)) { fprintf(stderr, "BAD_LR\n"); abort(); }
            int a, bc, b, c;
            split(root, (int)(l - 1), a, bc);
            split(bc, (int)(r - l + 1), b, c);
            long long s = nd[b].sub;
            printf("%lld\n", s);
            lastans = s;
            root = merge(a, merge(b, c));
        } else {
            fprintf(stderr, "BAD_TYPE\n"); abort();
        }
    }
    return 0;
}
