// UOJ #221 【NOI2016】循环之美
//
// 题意：统计不同的实数 x/y (1<=x<=n, 1<=y<=m)，其在 k 进制下小数部分是纯循环的。
// 纯循环 <=> 约分后分母 y' 满足 gcd(y', k) = 1；整数按题面算纯循环（对应 y'=1）。
// 不同数值 <=> 约分后的 (x', y')，于是答案 =
//     sum_{y<=m, gcd(y,k)=1} #{x<=n : gcd(x,y)=1}
//   = sum_{d<=min(n,m), gcd(d,k)=1} mu(d) * floor(n/d) * h(floor(m/d))
// 其中 h(t) = #{u<=t : gcd(u,k)=1}，以 rad(k) 为周期（rad(k) <= k <= 2000）。
// 记 f(d) = mu(d)*[gcd(d,k)=1]，需要前缀 F，用杜教筛：
//   f * 1 = [rad(n)|rad(k)]  =>  sum_{i<=x}(f*1)(i) = #{i<=x: 素数全来自 k}
//   即 k 的素因子集合上的光滑数个数，预先生成全部（<=1e9，最多几千个）。
//   G(x) = sum_{i<=x}(f*1)(i) = sum_{e<=x} F(floor(x/e))
//   => F(x) = G(x) - sum_{块} (r-l+1) * F(x/l)
#include <algorithm>
#include <cstdio>
#include <unordered_map>
#include <vector>

typedef long long ll;

static int LIM = 1;                     // 线性筛 / 前缀和的上限
static std::vector<int> kprimes;        // k 的素因子
static std::vector<ll> preF;            // f 的前缀和（d<=LIM）
static std::vector<ll> smooths;         // 素数全来自 k 的数（排序）
static std::unordered_map<ll, ll> memo; // 杜教筛缓存
static ll maxV = 1;
static int radK = 1, phiK = 1;
static std::vector<int> preH;           // preH[r] = #{1<=t<=r: gcd(t,k)=1}

static void genSmooth(int idx, ll cur) {
    if (idx == (int)kprimes.size()) {
        smooths.push_back(cur);
        return;
    }
    for (;;) {
        genSmooth(idx + 1, cur);
        if (cur > maxV / kprimes[idx]) break;
        cur *= kprimes[idx];
    }
}

static inline ll countSmooth(ll x) {
    return (ll)(std::upper_bound(smooths.begin(), smooths.end(), x) - smooths.begin());
}

// F(x) = sum_{d<=x, gcd(d,k)=1} mu(d)
static ll F(ll x) {
    if (x <= LIM) return preF[(size_t)x];
    std::unordered_map<ll, ll>::iterator it = memo.find(x);
    if (it != memo.end()) return it->second;
    __int128 res = countSmooth(x);
    for (ll l = 2, r; l <= x; l = r + 1) {
        r = x / (x / l);
        res -= (__int128)(r - l + 1) * F(x / l);
    }
    ll v = (ll)res;
    memo[x] = v;
    return v;
}

int main() {
    ll n = 0, m = 0;
    int k = 0;
    if (scanf("%lld %lld %d", &n, &m, &k) != 3) return 0;
    maxV = std::max(n, m);
    LIM = (int)std::min<ll>(2000000, maxV);
    if (LIM < 1) LIM = 1;

    // 分解 k，得到素因子、rad(k)、phi(rad(k))
    int t = k;
    for (int p = 2; (ll)p * p <= t; ++p) {
        if (t % p == 0) {
            kprimes.push_back(p);
            while (t % p == 0) t /= p;
        }
    }
    if (t > 1) kprimes.push_back(t);
    for (size_t i = 0; i < kprimes.size(); ++i) {
        radK *= kprimes[i];
        phiK *= (kprimes[i] - 1);
    }
    preH.assign((size_t)radK, 0);
    for (int r = 1; r < radK; ++r) {
        bool ok = true;
        for (size_t i = 0; i < kprimes.size(); ++i)
            if (r % kprimes[i] == 0) { ok = false; break; }
        preH[(size_t)r] = preH[(size_t)(r - 1)] + (ok ? 1 : 0);
    }

    // 光滑数表
    smooths.reserve(20000);
    genSmooth(0, 1);
    std::sort(smooths.begin(), smooths.end());
    memo.reserve(1u << 16);

    // 线性筛 mu，同时做 f 的前缀和
    std::vector<signed char> mu((size_t)LIM + 1, 0);
    std::vector<char> comp((size_t)LIM + 1, 0);
    std::vector<int> ps;
    ps.reserve(200000);
    mu[1] = 1;
    for (int i = 2; i <= LIM; ++i) {
        if (!comp[(size_t)i]) { ps.push_back(i); mu[(size_t)i] = -1; }
        for (size_t j = 0; j < ps.size(); ++j) {
            int p = ps[j];
            if ((ll)i * p > LIM) break;
            comp[(size_t)i * (size_t)p] = 1;
            if (i % p == 0) { mu[(size_t)i * (size_t)p] = 0; break; }
            mu[(size_t)i * (size_t)p] = (signed char)(-mu[(size_t)i]);
        }
    }
    preF.assign((size_t)LIM + 1, 0);
    for (int i = 1; i <= LIM; ++i) {
        bool ok = true;
        for (size_t j = 0; j < kprimes.size(); ++j)
            if (i % kprimes[j] == 0) { ok = false; break; }
        preF[(size_t)i] = preF[(size_t)(i - 1)] + (ok ? (ll)mu[(size_t)i] : 0);
    }

    ll L = std::min(n, m);
    __int128 acc = 0;
    for (ll l = 1, r; l <= L; l = r + 1) {
        ll qn = n / l, qm = m / l;
        r = std::min(n / qn, m / qm);
        if (r > L) r = L;
        ll fm = F(r) - F(l - 1);
        ll cnt = (qm / radK) * (ll)phiK + (ll)preH[(size_t)(qm % radK)];
        acc += (__int128)fm * qn * cnt;
    }
    printf("%lld\n", (ll)acc);
    return 0;
}
