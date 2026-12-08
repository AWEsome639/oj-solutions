// LOJ #3312 「ZJOI2020」传统艺能
// 广义线段树 (n 个点, 2n-1 个节点, 按先序给出 n-1 个内部节点的 m)
// k 次操作, 每次等概率选取 [1,n] 的一个子区间 [ql,qr] 执行 MODIFY(root,1,n,ql,qr);
// 求 k 次后 tag=1 的节点个数的期望 (mod 998244353).
//
// ---------- 算法 (自己推导, 见下方证明) ----------
// 期望线性: 答案 = sum_u P(u 最后有标记).
// 对节点 u=[l,r], 父节点 p=[fl,fr] (根设虚拟父, A_f=P_f=0), 令
//   T   = n(n+1)/2                        (区间总数)
//   A   = l*(n-r+1)                        (包含 S_u 的区间数)
//   P   = S(l-1)+S(n-r),  S(x)=x(x+1)/2    (与 S_u 无交的区间数)
//   A_f, P_f 为父节点的同型量 (S_u⊆S_p => A>=A_f, P>=P_f).
// 把一次操作对 u 的影响分成 5 个互斥类 (合起来恰为 T 个区间):
//   (1) A_f          : 包含父区间  -> 递归停在 p 或 p 的祖先, u 不被访问;
//                      此时 p 或更上层被打上 1, 故 "u 的祖先中有标记" = 1, u 的 tag 不变.
//   (2) A - A_f      : 包含 u 但不包含 p -> 递归恰好停在 u, tag[u] = 1,
//                      且 u 的祖先全被经过(pushdown 清空), 祖先标记并 = 0.
//   (3) P - P_f      : 与 u 无交但与 p 相交 -> u 不被访问; p 被经过,
//                      pushdown 传播到 u: tag[u] <- (祖先标记并) OR (tag[u]);
//                      祖先全被经过 => 祖先标记并 = 0.
//   (4) T - P - A    : 与 u 相交但不包含 u -> u 被经过, 先被父 pushdown 再自己 pushdown
//                      (自己 pushdown 一定清掉自己) => tag[u] = 0, 祖先并 = 0.
//   (5) P_f          : 与 p 无交 -> 整条祖先链都不被访问, 状态不变.
// (1)-(5) 的正确性: 递归访问节点 <=> 区间与 S_u 相交; 停在节点 <=> 区间包含 S_u;
//  "包含"关系沿树单调 (S_u⊆S_p), 所以停在 u 时父亲必不被包含; 经过 p 时 p 的 tag 在
//  pushdown 前恰好等于 "p 及其祖先的标记并", 链式 pushdown 把它原样灌给 u.
// 记 a = u 的祖先(不含 u)标记的 并, b = tag[u]; 只关心
//   f0 = P(a=0,b=0), f1 = P(a=1,b=0), f2 = P(b=1)  (f2 按 b 聚合),
// 则一次操作 (计方案数, 行向量 v' = v*M) 的转移矩阵
//   M = [ T-A        A_f        A-A_f        ]   第 i 行为从 f_i 出发的方案数
//       [ T-P-A      A_f+P_f    (A-A_f)+(P-P_f) ]
//       [ T-P-A      0          A+P           ]
// 即 v'[j] = sum_i v[i] * M[i][j]:
//   f0' = (T-A) f0 + (T-P-A) f1 + (T-P-A) f2
//   f1' = A_f f0 + (A_f+P_f) f1
//   f2' = (A-A_f) f0 + ((A-A_f)+(P-P_f)) f1 + (A+P) f2
// (逐类核对: (1)->f1, (2)->f2, (3)->f2, (4)->f0, (5)->不动; 每行 5 类互斥穷尽, 和均为 T.)
// 初值 v=(1,0,0), 节点贡献 = (v*M^k)[2] / T^k.  答案为所有节点贡献之和.
//
// 复杂度: O(n log k) (每个节点 3x3 矩阵快速幂), 空间 O(n).
// 实现: 按先序用栈建树(O(n), 不用递归, 防链退化爆栈); 全部 ll 防溢出.

#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

static const ll MOD = 998244353;
static const ll INV2 = (MOD + 1) / 2;  // 2 的逆元

static inline ll modpow(ll a, ll b) {
    ll r = 1 % MOD;
    a %= MOD;
    while (b > 0) {
        if (b & 1) r = r * a % MOD;
        a = a * a % MOD;
        b >>= 1;  // b 为 long long, 移位安全
    }
    return r;
}

struct Mat {
    ll a[3][3];
};

// 3x3 矩阵乘法: 每项 3 个 <MOD 的乘积之和, 用 unsigned long long 累加 (<=3e18, 不溢出)
static inline Mat matmul(const Mat &x, const Mat &y) {
    Mat z;
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            unsigned long long s = 0;
            s += (unsigned long long)x.a[i][0] * (unsigned long long)y.a[0][j];
            s += (unsigned long long)x.a[i][1] * (unsigned long long)y.a[1][j];
            s += (unsigned long long)x.a[i][2] * (unsigned long long)y.a[2][j];
            z.a[i][j] = (ll)(s % (unsigned long long)MOD);
        }
    }
    return z;
}

// 行向量 v <- v * m
static inline void vecmul(ll v[3], const Mat &m) {
    ll r[3];
    for (int j = 0; j < 3; ++j) {
        unsigned long long s = 0;
        s += (unsigned long long)v[0] * (unsigned long long)m.a[0][j];
        s += (unsigned long long)v[1] * (unsigned long long)m.a[1][j];
        s += (unsigned long long)v[2] * (unsigned long long)m.a[2][j];
        r[j] = (ll)(s % (unsigned long long)MOD);
    }
    v[0] = r[0];
    v[1] = r[1];
    v[2] = r[2];
}

int main() {
    int n = 0;
    long long k = 0;
    if (scanf("%d %lld", &n, &k) != 2) return 1;

    vector<int> a(n > 1 ? n - 1 : 0);
    for (int i = 0; i < n - 1; ++i) {
        if (scanf("%d", &a[i]) != 1) return 1;
    }

    const int N = 2 * n - 1;  // 节点总数
    vector<int> L(N), R(N), par(N, -1);

    // 按先序建树: 弹出节点 -> 若内部节点, 读下一个 m, 建左右儿子; 压栈时先右后左, 保证先序.
    L[0] = 1;
    R[0] = n;
    vector<int> stk;
    stk.reserve(N);
    stk.push_back(0);
    int cnt = 1, idx = 0;
    while (!stk.empty()) {
        int u = stk.back();
        stk.pop_back();
        if (L[u] == R[u]) continue;  // 叶子
        int m = a[idx++];
        int lc = cnt++, rc = cnt++;
        L[lc] = L[u]; R[lc] = m;   par[lc] = u;
        L[rc] = m + 1; R[rc] = R[u]; par[rc] = u;
        stk.push_back(rc);  // 右儿子后访问
        stk.push_back(lc);  // 左儿子先访问 (先序)
    }
    // cnt == 2n-1

    // S(x) = x(x+1)/2 mod MOD (x<=0 时取 0, 根节点虚拟父用 fl=0 会出 x=-1)
    auto S = [&](ll x) -> ll {
        if (x <= 0) return 0;
        return (x % MOD) * ((x + 1) % MOD) % MOD * INV2 % MOD;
    };

    const ll T = ((ll)n * (n + 1) / 2) % MOD;  // 区间总数 (取模)
    const ll invT = modpow(T, MOD - 2);        // n<=2e5<p 时 p∤n(n+1), 故模 p 下 T 可逆

    ll ans = 0;
    for (int u = 0; u < N; ++u) {
        ll Af = 0, Pf = 0;
        if (par[u] >= 0) {
            int p = par[u];
            Af = (ll)L[p] * (n - R[p] + 1) % MOD;
            Pf = (S((ll)L[p] - 1) + S((ll)n - R[p])) % MOD;
        }
        const ll A  = (ll)L[u] * (n - R[u] + 1) % MOD;          // 包含 u 的区间数
        const ll Ps = (S((ll)L[u] - 1) + S((ll)n - R[u])) % MOD; // 与 u 无交的区间数
        const ll B = (A - Af + MOD) % MOD;                       // A - Af
        const ll C = (Ps - Pf + MOD) % MOD;                      // P - Pf
        const ll D = ((T - Ps - A) % MOD + MOD) % MOD;           // T - P - A

        Mat M;
        M.a[0][0] = (T - A + MOD) % MOD;
        M.a[0][1] = Af;
        M.a[0][2] = B;
        M.a[1][0] = D;
        M.a[1][1] = (Af + Pf) % MOD;
        M.a[1][2] = (B + C) % MOD;
        M.a[2][0] = D;
        M.a[2][1] = 0;
        M.a[2][2] = (A + Ps) % MOD;

        // v = (1,0,0) * M^k
        ll v[3] = {1, 0, 0};
        long long kk = k;
        while (kk > 0) {
            if (kk & 1) vecmul(v, M);
            kk >>= 1;
            if (kk) M = matmul(M, M);
        }

        ans += v[2];
        if (ans >= MOD) ans -= MOD;
    }

    ans = ans * modpow(invT, k) % MOD;  // 除以 T^k
    printf("%lld\n", ans);
    return 0;
}
