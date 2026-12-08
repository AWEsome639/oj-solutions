// UOJ #394  ——  标准 IO（附件无 .h / grader.cpp，故必须自带 main）
//
// 题意：令 "好" 排列 = 满足 交换次数 = (1/2) * sum|i-p_i| 的排列。
//       等价于 321-avoiding 排列（已用 n<=7 全枚举验证，计数 = Catalan 数）。
//       求字典序严格大于 q 的 "好" 排列数 mod 998244353。
//
// 做法：
//  答案 = Catalan(n) - #(好排列 < q) - [q 本身是好排列]
//  #(<q)：逐位比较。已定前缀 q[1..i-1]，此时状态为 (h=前缀最大值, t=最后一个非记录值,
//  S=未使用的值)。可证明合法补全之充要条件是逐位 "放的值 > h 则成为新记录；
//  否则必须 > t 并成为新非记录"，且等价于：每一步只能 (a) 任取一个 >h 的值，或
//  (b) 取当前最小值（此时它 < h，作为非记录）。因此 #(剩余补全) 只依赖
//      p = #{x in S : x < h}, q = #{x in S : x > h}
//  且有闭式：  F(p,q) = C(p+2q, q) - C(p+2q, q-1)          （p=0 退化为 Catalan(q)）
//  （递推 F(p,q)=[p>0]F(p-1,q)+sum_{j=1..q}F(p+j-1,q-j) 与闭式在 p+q<=16 全等）
//
//  复杂度：记录分支要扫描的区间 (h, q_i) 在相邻记录之间互不相交，总长 <= n；
//          其余每步 O(1) 次树状数组前缀查询 => O(n log n)   （n<=6e5）
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>
#include <algorithm>
#include <string>

typedef long long ll;
typedef unsigned long long ull;

static const ll MOD = 998244353;

static std::vector<ll> FAC, IFAC;

static ll pw(ll b, ll e, ll m) {
    ll r = 1 % m; b %= m;
    while (e > 0) { if (e & 1LL) r = r * b % m; b = b * b % m; e >>= 1; }
    return r;
}
static void initFac(int n) {
    FAC.assign((size_t)n + 1, 1); IFAC.assign((size_t)n + 1, 1);
    for (int i = 1; i <= n; i++) FAC[i] = FAC[i - 1] * (ll)i % MOD;
    IFAC[n] = pw(FAC[n], MOD - 2, MOD);
    for (int i = n; i >= 1; i--) IFAC[i - 1] = IFAC[i] * (ll)i % MOD;
}
static inline ll C(int n, int k) {
    if (k < 0 || k > n || n < 0) return 0;
    return FAC[n] * IFAC[k] % MOD * IFAC[n - k] % MOD;
}
// F(p,q) = C(p+2q,q) - C(p+2q,q-1)
static inline ll F(int p, int q) {
    if (q == 0) return 1;
    ll r = (C(p + 2 * q, q) - C(p + 2 * q, q - 1)) % MOD;
    if (r < 0) r += MOD;
    return r;
}

// Fenwick：维护 "仍可用" 的标记，支持前缀计数
struct BIT {
    int n; std::vector<int> t;
    void init(int n_) {
        n = n_; t.assign((size_t)n + 1, 0);
        for (int i = 1; i <= n; i++) t[i] = i & (-i);   // 初始全为 1
    }
    void add(int i, int v) { for (; i <= n; i += i & (-i)) t[i] += v; }
    int sum(int i) const { int s = 0; for (; i > 0; i -= i & (-i)) s += t[i]; return s; }
};

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    std::vector<int> nsz((size_t)T);
    std::vector<std::vector<int> > qs((size_t)T);
    int maxn = 0;
    for (int tc = 0; tc < T; tc++) {
        int n; if (scanf("%d", &n) != 1) { n = 0; }
        nsz[tc] = n;
        qs[tc].assign((size_t)n, 0);
        for (int i = 0; i < n; i++) { if (scanf("%d", &qs[tc][i]) != 1) qs[tc][i] = 0; }
        if (n > maxn) maxn = n;
    }
    initFac(2 * maxn + 5);

    std::string out; out.reserve((size_t)T * 12);
    std::vector<char> avail; std::vector<int> q;
    BIT bit;

    for (int tc = 0; tc < T; tc++) {
        q = qs[tc];
        int n = nsz[tc];
        ll ans;
        if (n == 0) { ans = 0; }
        else {
            ll cat = C(2 * n, n) * pw((ll)n + 1, MOD - 2, MOD) % MOD;   // Catalan(n)
            avail.assign((size_t)n + 1, 1); avail[0] = 0;
            bit.init(n);

            int h = 0;          // 前缀最大值
            int t = 0;          // 最后一个非记录值（0 = 尚无）
            int mn = 1;         // 当前最小可用值
            int m = n;          // 可用个数
            ll less = 0;        // #(好排列 < q)
            bool alive = true;  // q 自身前缀是否合法

            for (int i = 0; i < n; i++) {
                if (mn <= n && mn <= t) { alive = false; break; }   // 剩余最小值 <= t：无法补全
                int qi = q[i];

                // (a) 非记录分支：只有 v = mn 且 mn < h 可行
                if (mn < h && mn < qi) {
                    int A = bit.sum(h - 1);       // #可用值 < h （包含 mn）
                    int p2 = A - 1;
                    less += F(p2, (m - 1) - p2);
                    if (less >= MOD) less -= MOD;
                }
                // (b) 记录分支：所有可用 v ∈ (h, qi)
                //     区间 (h, qi) 仅当 qi>h 时非空，且相邻记录的区间互不相交 => 总长 O(n)
                for (int v = h + 1; v <= qi - 1; v++) {
                    if (!avail[v]) continue;
                    int A = bit.sum(v - 1);
                    less += F(A, (m - 1) - A);
                    if (less >= MOD) less -= MOD;
                }

                // 推进 q[i]
                int v = qi;
                if (v > h) h = v;
                else if (v > t) t = v;
                else { alive = false; break; }

                avail[v] = 0; bit.add(v, -1); m--;
                while (mn <= n && !avail[mn]) mn++;
            }

            ans = cat - less % MOD - (alive ? 1 : 0);
            ans %= MOD; if (ans < 0) ans += MOD;
        }
        char buf[32];
        int len = snprintf(buf, sizeof(buf), "%lld", ans);
        out.append(buf, (size_t)len);
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
