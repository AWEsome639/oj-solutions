// UOJ #677 【NOI2021】密码箱
// 传统题（非交互、无 SPJ）：读入 n,q 与初始 W/E 串，支持 APPEND / FLIP(l,r) / REVERSE(l,r)，
// 每次修改后输出密码 a b（最简正有理数 a/b，a,b 对 998244353 取模）。
//
// 一、密码的矩阵形式
//   f 的定义即连分数 f(a_0..a_k) = [a_0; a_1, ..., a_k]。
//   令 M_W = [[1,0],[1,1]]，M_E = [[1,1],[0,1]] = M_W^T，
//   则密码 = (M_{s_1} M_{s_2} ... M_{s_m}) * (1,1)^T 的 分子/分母。
//   理由：把操作串倒着读，恰是从 1/1 出发的 Calkin-Wilf 路径
//        W: N/(N+D)，E: (N+D)/D；连分数与该路径一一对应（用样例 2/3、3/4、5/3、5/2 已验证），
//        而 Calkin-Wilf 上每个数对都互素 ⇒ 得到的 a,b 天然就是最简形式。
//
// 二、维护
//   只需维护整串的矩阵乘积，但 REVERSE 会改变元素的相对位置，线段树的区间分解做不到
//   （把 [l,r] 拆成若干块再逐块"反转"，块的先后顺序没变）⇒ 用 FHQ 隐式 treap：
//     每个子树存 P = 正序乘积、R = 逆序乘积；
//     REVERSE：交换左右儿子 + 交换 P,R；
//     FLIP   ：P -> R^T，R -> P^T，同时把自身字符取反；
//   两种标记可交换（T_flip∘T_rev == T_rev∘T_flip），各存一个 0/1 即可。
//
// 复杂度 O((n+q) log(n+q))，n,q <= 1e5，长度 <= 2e5。

#include <cstdio>

namespace {

const int MOD = 998244353;
const int MAXN = 200005;  // n + q <= 2e5

struct Mat {
    int a, b, c, d;  // [[a,b],[c,d]]
};

inline Mat mul(const Mat &x, const Mat &y) {
    Mat z;
    z.a = (int)((1LL * x.a * y.a + 1LL * x.b * y.c) % MOD);
    z.b = (int)((1LL * x.a * y.b + 1LL * x.b * y.d) % MOD);
    z.c = (int)((1LL * x.c * y.a + 1LL * x.d * y.c) % MOD);
    z.d = (int)((1LL * x.c * y.b + 1LL * x.d * y.d) % MOD);
    return z;
}

inline Mat trans(const Mat &x) {
    Mat z;
    z.a = x.a;
    z.b = x.c;
    z.c = x.b;
    z.d = x.d;
    return z;
}

inline Mat cmat(int c) {  // c: 0 -> 'W', 1 -> 'E'
    Mat z;
    if (c == 0) {  // [[1,0],[1,1]]
        z.a = 1; z.b = 0; z.c = 1; z.d = 1;
    } else {       // [[1,1],[0,1]]
        z.a = 1; z.b = 1; z.c = 0; z.d = 1;
    }
    return z;
}

int lc[MAXN], rc[MAXN], sz[MAXN];
unsigned pri[MAXN];
unsigned char ch[MAXN];                  // 0 = 'W', 1 = 'E'
Mat P[MAXN], R[MAXN];                    // 子树正序 / 逆序乘积
unsigned char revTag[MAXN], flpTag[MAXN];

int ntot = 0;
unsigned rngState = 881726454u;

inline unsigned rngNext() {
    rngState ^= rngState << 13;
    rngState ^= rngState >> 17;
    rngState ^= rngState << 5;
    return rngState;
}

void applyFlip(int x) {
    if (!x) return;
    ch[x] ^= 1u;
    Mat np = trans(R[x]);
    Mat nr = trans(P[x]);
    P[x] = np;
    R[x] = nr;
    flpTag[x] ^= 1u;
}

void applyRev(int x) {
    if (!x) return;
    int t = lc[x];
    lc[x] = rc[x];
    rc[x] = t;
    Mat tp = P[x];
    P[x] = R[x];
    R[x] = tp;
    revTag[x] ^= 1u;
}

void push(int x) {
    if (revTag[x]) {
        applyRev(lc[x]);
        applyRev(rc[x]);
        revTag[x] = 0;
    }
    if (flpTag[x]) {
        applyFlip(lc[x]);
        applyFlip(rc[x]);
        flpTag[x] = 0;
    }
}

void pull(int x) {
    int l = lc[x], r = rc[x];
    sz[x] = sz[l] + 1 + sz[r];
    Mat m = cmat((int)ch[x]);
    P[x] = mul(mul(P[l], m), P[r]);
    R[x] = mul(mul(R[r], m), R[l]);
}

int newNode(unsigned char c) {
    int x = ++ntot;
    lc[x] = 0;
    rc[x] = 0;
    sz[x] = 1;
    pri[x] = rngNext();
    ch[x] = c;
    P[x] = cmat((int)c);
    R[x] = P[x];
    revTag[x] = 0;
    flpTag[x] = 0;
    return x;
}

void split(int x, int k, int &a, int &b) {  // 前 k 个 -> a，其余 -> b
    if (!x) {
        a = 0;
        b = 0;
        return;
    }
    push(x);
    if (sz[lc[x]] >= k) {
        split(lc[x], k, a, lc[x]);
        b = x;
        pull(b);
    } else {
        split(rc[x], k - sz[lc[x]] - 1, rc[x], b);
        a = x;
        pull(a);
    }
}

int mergeTree(int a, int b) {
    if (!a) return b;
    if (!b) return a;
    if (pri[a] > pri[b]) {
        push(a);
        rc[a] = mergeTree(rc[a], b);
        pull(a);
        return a;
    }
    push(b);
    lc[b] = mergeTree(a, lc[b]);
    pull(b);
    return b;
}

char strBuf[MAXN];
char outBuf[1 << 22];
int outPos = 0;
const int outCap = (int)sizeof(outBuf) - 64;

void emit(int rt) {
    long long a = P[rt].a + (long long)P[rt].b;
    long long b = P[rt].c + (long long)P[rt].d;
    if (outPos > outCap) {
        fwrite(outBuf, 1, (size_t)outPos, stdout);
        outPos = 0;
    }
    outPos += snprintf(outBuf + outPos, 64, "%lld %lld\n", a % MOD, b % MOD);
}

}  // namespace

int main() {
    int n = 0, q = 0;
    if (scanf("%d %d", &n, &q) != 2) return 0;
    if (scanf("%s", strBuf) != 1) return 0;

    // 哨兵 0 号结点：空子树的乘积为单位矩阵
    P[0].a = 1; P[0].b = 0; P[0].c = 0; P[0].d = 1;
    R[0] = P[0];
    sz[0] = 0;

    int root = 0;
    for (int i = 0; i < n; ++i) {
        root = mergeTree(root, newNode((unsigned char)(strBuf[i] == 'E' ? 1 : 0)));
    }
    emit(root);

    char op[16];
    for (int i = 0; i < q; ++i) {
        if (scanf("%15s", op) != 1) break;
        if (op[0] == 'A') {
            char c[4];
            if (scanf("%3s", c) != 1) break;
            root = mergeTree(root, newNode((unsigned char)(c[0] == 'E' ? 1 : 0)));
        } else {
            int l = 0, r = 0;
            if (scanf("%d %d", &l, &r) != 2) break;
            int A = 0, B = 0, C = 0;
            split(root, l - 1, A, B);       // A: [1, l-1]
            split(B, r - l + 1, B, C);      // B: [l, r]
            if (op[0] == 'F') {
                applyFlip(B);
            } else {
                applyRev(B);
            }
            root = mergeTree(mergeTree(A, B), C);
        }
        emit(root);
    }
    if (outPos > 0) fwrite(outBuf, 1, (size_t)outPos, stdout);
    return 0;
}
