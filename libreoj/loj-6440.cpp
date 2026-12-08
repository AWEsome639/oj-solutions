// LOJ #6440 万能欧几里得
// 求 C = sum_{x=1}^{L} A^x * B^{floor((P*x+R)/Q)}  (mod 998244353)，A,B 为 N*N 矩阵。
// 复杂度 O(N^3 log^2 C)，C = max(P,Q,R,L)；递归层数 O(log C)。
//
// ============================ 一、把求和写成"单词的累加量" ============================
// 在平面上从 (0,0) 沿折线走到 (L, y_L)，其中 y_x = floor((Px+R)/Q)。
// 折线写成单词：第 x 个 R 之前恰放 d_x = y_x - y_{x-1} 个 U（y_0 := 0），
//   W = prod_{x=1..L} ( U^{d_x} R )。
// 维护"状态" P（初值 I）：U 表示右乘 B（P <- P*B），R 表示左乘 A（P <- A*P）。
// 归纳可知第 x 个 R 之后 P = A^x * B^{y_x}，恰好是所求的第 x 项；故每次 R 时把 P 累加进答案。
// 于是 答案 = 单词 W 的累加和。
//
// ============================ 二、块的代数（(M,N,S) 与复合） ============================
// 一段操作记为块 (M,N,S)，含义： 状态 P -> M*P*N，累加量增加 M*S*N。
// （块内的 M 恒为 A 的幂、N 恒为 B 的幂，所以 M、N 与 P 可换序，S 在 P=I 下算出即可。）
// 复合（先 x 后 y）：
//   M = y.M * x.M,  N = x.N * y.N,  S = x.S + x.M * y.S * x.N
// 最后一项的来历：y 的每个角点都整体左乘了 x.M、右乘了 x.N。
// 单步原子： U = (I, B, 0)（右乘 B，不累加）， R = (A, I, A)（左乘 A 并累加 A）。
//
// ============================ 三、递归（类欧几里得的推广） ============================
// solve(n,a,b,c,U,R) 返回单词 W(n,a,b,c) = prod_{x=1..n}(U^{y_x-y_{x-1}} R) 的块，
// 其中 y_x = floor((a*x+b)/c)。
//
// (1) 顶层： y_x = floor(R/Q) + floor((Px + R%Q)/Q)，多出的 floor(R/Q) 个 U 对每列相同，
//     是整个单词的前缀，故在 main 里先乘 U^{floor(R/Q)}，递归只处理 b = R%Q。
//
// (2) a >= c： 令 q = a/c，则 y_x = q*x + floor(((a%c)x+b)/c)，
//     即每列恰好多出 q 个 U，且紧贴在该列的 R 之前 => 把 R 原子换成 U^q * R 再递归。
//     （这一支是尾递归，代码里写成循环，栈深度只与辗转相除层数同阶。）
//
// (3) 递归内部 b %= c： 把全部 y_x（含 y_0）同时平移同一个常数，d_x 不变，单词一模一样。
//     注意 (1) 是"绝对 y 值"，不能用这条；两种情况的区别正是 (1) 里那个前缀。
//
// (4) 0 < a,b < c（真正的"交换"步）： 记 m = floor((a*n+b)/c)，即 U 的总个数。
//     第 j 个 U 出现在第 x_j = ceil((j*c-b)/a) 个 R 之前。于是
//       首部：x_1 - 1 = floor((c-b-1)/a) =: alpha 个 R；
//       第 j 与第 j+1 个 U 之间：x_{j+1} - x_j 个 R，而
//         x_{j+1} - x_j = floor(((j+1)c-b-1)/a) - floor((j*c-b-1)/a)
//                       = y'_j - y'_{j-1},   y'_j := floor((j*c + (c-b-1))/a)；
//       末尾：n + 1 - x_m = n - floor((m*c-b-1)/a) =: beta 个 R。
//     所以中间那段恰是"U 与 R 互换"后的同类问题 (m-1, c, c-b-1, a)，
//       W(n,a,b,c) = R^alpha * U * W(m-1, c, c-b-1, a)[U<->R] * R^beta 。
//     互换只改变"哪个原子带累加"，块照原样复合即可（不需要转置）。
//     注：调用时 b' = c-b-1 可能 >= c' = a，下一层用 (3) 约掉，其差额恰被 y'_0 = floor(b'/a)
//     抵掉（即 (3) 的合理性），所以此处直接传 b' 即可。
//     m = 0 表示没有 U，答案为 R^n；a = 0 同理。
//
// 每层把 (a,c) 做一次辗转相除（a%c 或交换后 a'=c 再取模），层数 O(log C)。
//
// ============================ 四、溢出与边界 ============================
// a*n、m*c 可达 1e36 => 用 __int128；矩阵乘用 unsigned long long 分段取模（每 16 项）；
// 指数全用 long long，移位只作用在 long long 上（不存在 int 移位 >= 32 的 UB）。
#include <bits/stdc++.h>
using namespace std;

static const int MOD = 998244353;
static const int MAXN = 20;
static int N;  // 矩阵阶数

struct Mat {
    int v[MAXN][MAXN];
    Mat() { memset(v, 0, sizeof(v)); }
};

static Mat matIdent() {
    Mat r;
    for (int i = 0; i < N; i++) r.v[i][i] = 1;
    return r;
}

// z = x*y (mod MOD)
static Mat matMul(const Mat &x, const Mat &y) {
    Mat z;
    for (int i = 0; i < N; i++) {
        unsigned long long acc[MAXN];
        for (int j = 0; j < N; j++) acc[j] = 0;
        for (int k = 0; k < N; k++) {
            unsigned long long xik = (unsigned long long)x.v[i][k];
            if (xik) {
                const int *yk = y.v[k];
                for (int j = 0; j < N; j++) acc[j] += xik * (unsigned long long)yk[j];
            }
            // 每项 < (MOD-1)^2 ≈ 9.97e17，16 项 < 1.6e19 < 2^64，可安全累加后取模
            if ((k & 15) == 15)
                for (int j = 0; j < N; j++) acc[j] %= MOD;
        }
        for (int j = 0; j < N; j++) z.v[i][j] = (int)(acc[j] % MOD);
    }
    return z;
}

static Mat matAdd(const Mat &x, const Mat &y) {
    Mat z;
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++) {
            int s = x.v[i][j] + y.v[i][j];  // 两者均 < MOD
            z.v[i][j] = s >= MOD ? s - MOD : s;
        }
    return z;
}

// 块 (M,N,S)：状态 P -> M*P*N，累加 M*S*N
struct Node {
    Mat M, N, S;
};

static Node nodeIdent() {
    Node r;
    r.M = matIdent();
    r.N = matIdent();  // S = 0
    return r;
}

static Node compose(const Node &x, const Node &y) {  // 先 x 再 y
    Node r;
    r.M = matMul(y.M, x.M);
    r.N = matMul(x.N, y.N);
    r.S = matAdd(x.S, matMul(matMul(x.M, y.S), x.N));
    return r;
}

static Node nodePow(Node base, long long e) {  // e >= 0
    Node r = nodeIdent();
    while (e) {
        if (e & 1) r = compose(r, base);
        e >>= 1;
        if (e) base = compose(base, base);
    }
    return r;
}

// W(n,a,b,c) 的块；U = 上步原子（右乘 B），R = 右步原子（左乘 A 并累加）
static Node solve(long long n, long long a, long long b, long long c,
                  const Node &U, const Node &R0) {
    Node R = R0;  // (2) 会改写右步原子，故取局部副本
    for (;;) {
        if (n == 0) return nodeIdent();
        b %= c;                             // (3) 只平移 y_0，d_x 不变
        if (a == 0) return nodePow(R, n);    // y 恒为 0
        if (a >= c) {                        // (2) 每列多出 a/c 个 U，紧贴该列 R 之前
            R = compose(nodePow(U, a / c), R);
            a %= c;
            continue;
        }
        __int128 num = (__int128)a * n + b;
        long long m = (long long)(num / c);  // U 的总个数
        if (m == 0) return nodePow(R, n);    // 没有 U
        long long alpha = (c - b - 1) / a;   // 首个 U 之前的 R 数
        __int128 num2 = (__int128)m * c - b - 1;
        long long beta = n - (long long)(num2 / a);  // 末个 U 之后的 R 数
        // (4) W = R^alpha * U * W(m-1, c, c-b-1, a)[U/R 互换] * R^beta
        Node mid = solve(m - 1, c, c - b - 1, a, R, U);
        Node res = compose(nodePow(R, alpha), U);
        res = compose(res, mid);
        res = compose(res, nodePow(R, beta));
        return res;
    }
}

int main() {
    long long P, Q, R, L;
    int n0;
    if (scanf("%lld %lld %lld %lld %d", &P, &Q, &R, &L, &n0) != 5) return 0;
    N = n0;
    Mat A, B;
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++) scanf("%d", &A.v[i][j]);
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++) scanf("%d", &B.v[i][j]);

    Node up;                 // U：右乘 B，不累加
    up.M = matIdent();
    up.N = B;
    Node rt;                 // R：左乘 A，累加 A
    rt.M = A;
    rt.N = matIdent();
    rt.S = A;

    // 顶层 y_x = floor(R/Q) + floor((Px + R%Q)/Q)：多出的 U 是全局前缀
    Node ans = compose(nodePow(up, R / Q), solve(L, P, R % Q, Q, up, rt));

    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            printf("%d%c", ans.S.v[i][j], j + 1 == N ? '\n' : ' ');
    return 0;
}
