// LOJ #6353 「CodePlus 2018 4 月赛」组合数问题 2
//
// 题意：给定 n,k，从所有 C(a,b) (0<=b<=a<=n) 中选 k 个互不相同的（(a,b) 不同即不同），
//       使它们的和最大，输出和 mod 1e9+7。数据保证可选元素不少于 k 个。
//
// ==================== 算法与正确性证明（自己推导） ====================
// 记第 a 行的序列为 C(a,0), C(a,1), ..., C(a,a)。
//
// 【引理 1】第 a 行关于 b 单峰：先严格递增到 b=floor(a/2)，再对称地递减；
//           即 C(a,b) <= C(a,b+1) 当且仅当 b < (a-1)/2。
//           证明：C(a,b+1)/C(a,b) = (a-b)/(b+1)，该比值 >=1 当且仅当 a-b >= b+1
//           即 b <= (a-1)/2。证毕。
//
// 【引理 2】固定一行时，"选出该行若干元素"在最优解中一定对应中心向两侧的一段
//           连续区间 [l,r]（l<=floor(a/2)<=r）。理由：若选了 b，而某个更靠近中心的
//           b'（|b'-a/2| < |b-a/2|）没选，则把 b 换成 b' 后和不会变小；反复替换即得
//           区间形状。故每行只需按"中心优先"的顺序枚举。
//
// 【引理 3】把每行看成左右两个前沿（从中心向外的下一个待选元素），
//           则"每行尚未取走的最大元素"就在堆里；弹出堆顶即得当前全局最大值，
//           弹出后把该行同一侧的下一个元素压入，即可维持不变量。
//
// 【引理 4（惰性激活）】第 a 行的最大值 M(a)=C(a,floor(a/2)) 随 a 单调不减：
//           a+1=2m 时 C(2m,m)=C(2m-1,m-1)+C(2m-1,m)>=C(2m-1,m-1)；
//           a+1=2m+1 时 C(2m+1,m)=C(2m,m)+C(2m,m-1)>=C(2m,m)。证毕。
//           于是未激活的行 a'<=a 的所有元素 <= M(a)。每次弹堆顶前，只要
//           M(下一个未激活行) < 堆顶，就说明所有更小的行都不可能有元素进入前 k 个；
//           若 M >= 堆顶则先激活该行。故堆顶始终是全体未取元素中的最大值。
//           （实现中比较用 -1e-12 的容差，只影响"多激活/晚激活"，不影响和：
//             晚激活时堆会先被取空，代码随后仍会按行号从大到小激活，值更大的先出。）
//
// 【引理 5】按非增序取前 k 个元素的和就是最大和：任何 k 元子集的和 <= 前 k 大之和。
//
// 【比较方式】组合数极大（C(1e6,5e5) 约 30 万位），不能直接存整数。
//   用 log C(a,b) = log a! - log b! - log(a-b)! 比较。log 阶乘前缀和用
//   double-double（two-sum 误差无损变换）累加，单次表示误差 ~1e-25，
//   累加过程中主导误差是 log(i) 的 double 表示误差（每项 <=1.5e-15，
//   1e6 项随机游走约 1e-12，最坏 1e-9），而相邻元素 log 差最小约 1e-6
//   （同行为 (m+1)/m 的比值），因此大小关系分辨可靠；真正相等的元素
//   谁先出堆不影响和（值相同）。
//
// 复杂度：预处理 O(n)；取元素 O((k + R) log(k + R))，R 为被激活的行数
//   （k<=1e5 时 R 只有几十，因为 M(n-x) 按 2^x 量级下降）。
//   空间 O(n)。
//
// 注意：没有任何 clamp；b 的合法性由区间端点 l>=0、r<=a 显式保证。
// ====================================================================

#include <bits/stdc++.h>
using namespace std;

static const int MOD = 1000000007;

// ---------- double-double：比较用的高精度 log 值 ----------
struct D2 {
    double hi, lo;
};

static inline void two_sum(double a, double b, double &s, double &e) {
    s = a + b;
    double bp = s - a;
    e = (a - (s - bp)) + (b - bp);
}

static inline D2 dd_add(D2 x, D2 y) {
    double s, e;
    two_sum(x.hi, y.hi, s, e);
    e += x.lo + y.lo;
    double h = s + e;
    double l = e - (h - s);
    return D2{h, l};
}

static inline D2 dd_neg(D2 x) { return D2{-x.hi, -x.lo}; }
static inline D2 dd_sub(D2 x, D2 y) { return dd_add(x, dd_neg(y)); }

// 两者都已归一化（|lo| <= ulp(hi)/2），可按字典序精确比较
static inline bool dd_less(D2 x, D2 y) {
    if (x.hi != y.hi) return x.hi < y.hi;
    return x.lo < y.lo;
}

static int n, k;
static vector<int> fac, ifac;   // 阶乘 / 阶乘逆元 mod p
static vector<D2> lf;           // log(i!) 的前缀和（double-double）
static vector<int> rowL, rowR;  // 每行已取区间的左右端点（惰性初始化）

static inline D2 logC(int a, int b) {
    return dd_sub(dd_sub(lf[a], lf[b]), lf[a - b]);
}

static inline int Cmod(int a, int b) {
    long long r = (long long)fac[a] * (long long)ifac[b] % MOD;
    r = r * (long long)ifac[a - b] % MOD;
    return (int)r;
}

static int modpow(long long b, long long e) {
    long long r = 1 % MOD;
    b %= MOD;
    while (e > 0) {
        if (e & 1) r = r * b % MOD;
        b = b * b % MOD;
        e >>= 1;
    }
    return (int)r;
}

struct Node {
    D2 w;   // log C(a,b)
    int a, b;
};

// 大顶堆：w 大者优先
struct NodeCmp {
    bool operator()(const Node &x, const Node &y) const {
        return dd_less(x.w, y.w);
    }
};

int main() {
    if (scanf("%d %d", &n, &k) != 2) return 0;

    fac.assign(n + 1, 1);
    ifac.assign(n + 1, 1);
    for (int i = 1; i <= n; ++i) fac[i] = (int)((long long)fac[i - 1] * i % MOD);
    ifac[n] = modpow(fac[n], MOD - 2);
    for (int i = n; i >= 1; --i) ifac[i - 1] = (int)((long long)ifac[i] * i % MOD);

    lf.assign(n + 1, D2{0.0, 0.0});
    for (int i = 1; i <= n; ++i) lf[i] = dd_add(lf[i - 1], D2{log((double)i), 0.0});

    rowL.assign(n + 1, -1);
    rowR.assign(n + 1, -1);

    priority_queue<Node, vector<Node>, NodeCmp> pq;

    int nxt = n;  // 下一个待激活的行（从 n 往 0）
    // 激活一行：把它当前唯一可取（也是最大）的中心元素压入堆
    auto activate = [&](int a) {
        int c = a / 2;  // floor(a/2)，该行最大值位置
        rowL[a] = rowR[a] = c;
        pq.push(Node{logC(a, c), a, c});
    };

    activate(n);
    --nxt;

    long long ans = 0;
    for (int cnt = 0; cnt < k; ++cnt) {
        // 惰性激活：保证堆顶 = 全体剩余元素的最大值（引理 3、4）
        while (nxt >= 0) {
            D2 m = logC(nxt, nxt / 2);
            if (!pq.empty()) {
                // 若 M(nxt) 比堆顶小（留 1e-12 容差），更小的行不可能有更大元素
                D2 lim = dd_add(pq.top().w, D2{-1e-12, 0.0});
                if (dd_less(m, lim)) break;
            }
            activate(nxt);
            --nxt;
        }

        Node u = pq.top();
        pq.pop();

        ans += Cmod(u.a, u.b);
        if (ans >= MOD) ans -= MOD;

        const int a = u.a, b = u.b;
        // 向两侧扩展：只有弹出的元素正好是当前区间端点时才向外推一个
        if (b == rowL[a] && rowL[a] > 0) {
            int nb = rowL[a] - 1;
            rowL[a] = nb;
            pq.push(Node{logC(a, nb), a, nb});
        }
        if (b == rowR[a] && rowR[a] < a) {
            int nb = rowR[a] + 1;
            rowR[a] = nb;
            pq.push(Node{logC(a, nb), a, nb});
        }
    }

    printf("%d\n", (int)ans);
    return 0;
}
