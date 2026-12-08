// loj-2028 「SHOI2016」随机序列
// 题意：n 个数 a_1..a_n，在每相邻两数之间独立插入 + - * 之一，
//       求所有 3^{n-1} 个表达式的值之和（mod 1e9+7），支持单点修改（永久）。
// 做法：从左到右扫描，维护两个量为“对所有运算符选择求和”后的量：
//       S = 已经结算完的项的贡献之和，T = 当前正在累乘的项的贡献。
//       初始 S=0, T=a_1。对下一个数 a（共有 cnt 个分支），三种符号：
//         '+'：S'=S+T, T'= a
//         '-'：S'=S+T, T'=-a
//         '*'：S'=S,   T'=T*a
//       对分支求和得：S' = 3S + 2T，T' = a*T（+/- 的常数项互相抵消），
//       即 [S';T'] = [[3,2],[0,a]] * [S;T]。最终答案 = S + T。
//       线段树维护 2x2 矩阵连乘（第 2..n 位各一个矩阵），点修改即改矩阵；
//       a_1 只影响初始向量。复杂度 O((n+Q) log n * 8)。
#include <cstdio>
#include <cstring>
using namespace std;

typedef long long ll;
static const ll MOD = 1000000007LL;

struct Mat {
    ll v[2][2];
};

Mat mul(const Mat &A, const Mat &B) {  // A*B
    Mat C;
    for (int i = 0; i < 2; i++)
        for (int j = 0; j < 2; j++) {
            __int128 s = 0;
            for (int k = 0; k < 2; k++) s += (__int128)A.v[i][k] * B.v[k][j];
            C.v[i][j] = (ll)(s % MOD);
        }
    return C;
}

static int n, Q;
static ll a[100005];
static Mat seg[400005];
static bool emptyNode[400005];

void build(int node, int l, int r) {
    if (l == r) {
        // 位置 l (2<=l<=n) 的矩阵
        seg[node].v[0][0] = 3;
        seg[node].v[0][1] = 2;
        seg[node].v[1][0] = 0;
        seg[node].v[1][1] = a[l] % MOD;
        return;
    }
    int mid = (l + r) >> 1;
    build(node << 1, l, mid);
    build(node << 1 | 1, mid + 1, r);
    seg[node] = mul(seg[node << 1 | 1], seg[node << 1]);  // 右乘左（按位置顺序作用）
}

void update(int node, int l, int r, int pos) {
    if (l == r) {
        seg[node].v[0][0] = 3;
        seg[node].v[0][1] = 2;
        seg[node].v[1][0] = 0;
        seg[node].v[1][1] = a[pos] % MOD;
        return;
    }
    int mid = (l + r) >> 1;
    if (pos <= mid)
        update(node << 1, l, mid, pos);
    else
        update(node << 1 | 1, mid + 1, r, pos);
    seg[node] = mul(seg[node << 1 | 1], seg[node << 1]);
}

int main() {
    scanf("%d %d", &n, &Q);
    for (int i = 1; i <= n; i++) scanf("%lld", &a[i]);
    if (n >= 2) build(1, 2, n);
    while (Q--) {
        int t;
        ll v;
        scanf("%d %lld", &t, &v);
        a[t] = v;
        if (t >= 2) update(1, 2, n, t);
        // 初始向量 (S,T) = (0, a_1)
        ll S = 0, T = a[1] % MOD;
        if (n >= 2) {
            // 整段矩阵作用到初始向量
            ll nS = (seg[1].v[0][0] * S + seg[1].v[0][1] * T) % MOD;
            ll nT = (seg[1].v[1][0] * S + seg[1].v[1][1] * T) % MOD;
            S = nS;
            T = nT;
        }
        printf("%lld\n", (S + T) % MOD);
    }
    return 0;
}
