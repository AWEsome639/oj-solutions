// UOJ #188 【UR #13】Sanrd
//
// 结论（由题面算法直接推出）：设 n = p1^a1 p2^a2 ... pk^ak（p1<p2<...<pk），
// 算法结束时 p 的值 = 质因子可重集中“次大”的那个元素：
//   * 若 ak >= 2  -> 答案 pk          （最大的那个素因子出现 >=2 次，次大仍是它）
//   * 若 ak == 1  -> 答案 p(k-1)       （去掉唯一一个 pk 后剩余部分的最大素因子）
//   * n=1 或 n 为素数 -> 0
// 等价写法：f(n) = lpf( n / lpf(n) )（lpf 为最大素因子，lpf(1)=0）。
//
// 于是 sum_{n<=N} f(n) 按“次大素因子 q”分类。令 q 为素数，
//   情形 A：n = q^a * s，a>=2，s 的所有素因子 < q，且没有更大的素因子   -> f(n)=q
//   情形 B：n = q^a * s * P，a>=1，s 的所有素因子 < q，P>q 为素数      -> f(n)=q
// 两情形互不重叠且穷尽所有 f(n)>0 的 n。（B 中 P 唯一，A 中不含 P）
// 对固定 q、固定 s，A 贡献 1（每个 a>=2），B 贡献 pi(floor(N/(q^a s))) - pi(q)。
// 枚举 s 只需枚举 “q-光滑以下”（所有素因子 < q）且 s <= N/q^2 的那些数，用 DFS。
// pi 表：Lucy_Hedgehog 筛，对 N 的 O(sqrt(N)) 个 floor(N/i) 值 + 小值表一次建好。
//
// 复杂度：pi 表 O(N^{3/4}/log N)，枚举 O(sum_q psi(N/q^2, q))。
// 实测 N=1e11 全程 0.3 s 量级。

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include <vector>
#include <algorithm>

using namespace std;
typedef long long ll;

static ll N;                       // 当前前缀和的右端点
static int M;                      // floor(sqrt(N))
static vector<int> piSmall;        // piSmall[x] = pi(x), x <= M
static vector<int> plist;          // primes <= M
static vector<ll>  wv;             // 降序的 floor(N/i) 去重值，1-indexed
static vector<ll>  gg;             // gg[i] = pi(wv[i])
static vector<int> idS, idB;       // 值 -> 下标：小值按值、大值按 N/x
static int tot;

static inline int idxv(ll x){      // x 必是 floor(N/d) 形式
    if (x <= (ll)M) return idS[(int)x];
    return idB[(int)(N / x)];
}
static inline ll PI(ll x){         // 素数计数
    if (x <= 0) return 0;
    if (x <= (ll)M) return piSmall[(int)x];
    return gg[idB[(int)(N / x)]];
}

// ---- 建 pi 表（Lucy_Hedgehog / Min_25 的素数计数筛）----
static void build(ll n){
    N = n;
    M = (int)sqrtl((long double)N);
    while ((ll)(M + 1) * (M + 1) <= N) ++M;
    while ((ll)M * M > N) --M;

    vector<char> comp((size_t)M + 1, 0);
    piSmall.assign((size_t)M + 1, 0);
    plist.clear();
    for (int i = 2; i <= M; ++i){
        if (!comp[(size_t)i]){
            plist.push_back(i);
            for (ll j = (ll)i * i; j <= M; j += i) comp[(size_t)j] = 1;
        }
        piSmall[(size_t)i] = piSmall[(size_t)i - 1] + (comp[(size_t)i] ? 0 : 1);
    }

    wv.clear(); wv.push_back(0);
    for (ll l = 1, r; l <= N; l = r + 1){ r = N / (N / l); wv.push_back(N / l); }
    tot = (int)wv.size() - 1;

    idS.assign((size_t)M + 1, 0);
    idB.assign((size_t)M + 1, 0);
    for (int i = 1; i <= tot; ++i){
        if (wv[(size_t)i] <= (ll)M) idS[(size_t)wv[(size_t)i]] = i;
        else idB[(size_t)(N / wv[(size_t)i])] = i;
    }

    gg.assign((size_t)tot + 1, 0);
    for (int i = 1; i <= tot; ++i) gg[(size_t)i] = wv[(size_t)i] - 1;
    for (ll p = 2; p * p <= N; ++p){
        if (piSmall[(size_t)p] == piSmall[(size_t)(p - 1)]) continue;   // p 非素数
        ll sp = piSmall[(size_t)(p - 1)], pp = p * p;
        for (int i = 1; i <= tot && wv[(size_t)i] >= pp; ++i)
            gg[(size_t)i] -= gg[(size_t)idxv(wv[(size_t)i] / p)] - sp;
    }
}

// ---- 对固定 q，DFS 枚举所有“q-光滑以下”的 s <= N/q^2 ----
static int g_j;                    // < q 的素数个数（plist[0..g_j-1]）
static ll  g_q, g_piq, g_L, g_n;
static ll  g_ans;                  // 该 q 的加权前系数（未乘 q）

static void rec(int start, ll cur){
    ll lim = g_n / cur;            // floor(N/cur)
    ll qa = g_q; int e = 1;
    while (qa <= lim){
        ll x = lim / qa;           // = floor(N/(cur*q^a))
        if (x > g_q) g_ans += PI(x) - g_piq;   // 情形 B：素数 P in (q, x]
        if (e >= 2) g_ans += 1;                // 情形 A：n = q^a * cur
        if (qa > lim / g_q) break;
        qa *= g_q; ++e;
    }
    for (int k = start; k < g_j; ++k){
        ll p = plist[(size_t)k];
        if (p > g_L / cur) break;
        ll c = cur * p;
        for (;;){
            rec(k + 1, c);
            if (c > g_L / p) break;
            c *= p;
        }
    }
}

// ---- V(n) = sum_{m<=n} f(m) ----
static ll pref(ll n){
    if (n < 2) return 0;
    build(n);
    g_n = n;
    ll ans = 0;
    for (int jj = 0; jj < (int)plist.size(); ++jj){
        ll q = plist[(size_t)jj];
        g_j = jj; g_q = q; g_piq = jj + 1;     // pi(q) = jj+1
        g_L = n / (q * q);                     // s 的上界
        g_ans = 0;
        rec(0, 1);
        ans += q * g_ans;
    }
    return ans;
}

int main(){
    ll l, r;
    if (scanf("%lld %lld", &l, &r) != 2) return 0;
    printf("%lld\n", pref(r) - pref(l - 1));
    return 0;
}
