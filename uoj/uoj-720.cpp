// UOJ #720 【北大集训2021】随机数据
// 朴素版：按 gcd(n,d) 拆成若干独立环，环上 L 小时用子集 minimax DP。
// 语义：游戏分解 = B 的总和 = 各环独立博弈值之和（每轮 A 在某环取一件，B 只能在同一环回应）。
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;

static ll N, D;      // n, d
static int M, Q;     // m, q
static vector<int> W;

static ll G;         // gcd(n,d) 环数
static ll L;         // 每环长度 n/gcd
static ll gcdll(ll a, ll b){ while(b){ ll t=a%b; a=b; b=t; } return a; }
static const int LIM_L = 12;   // 朴素：环长上限
static const int LIM_G = 200000;

// 某环 r 的每位置价值
static vector<vector<int>> compVal;    // compVal[r][k]
static vector<vector<char>> avail;     // avail[r][k]

// 映射：物品 x -> (环 r, 环内位置 k)
static inline void locate(ll x, ll &r, ll &k) {
    r = x % G;
    ll K = (x - r) / G;          // = (k * d') mod L,  d' = d/g
    // k = K * (d')^{-1} mod L  -> 预计算逆元表
    static ll dinv = -1;
    if (dinv < 0) {
        ll dp = (D / G) % L;
        dinv = 1;
        for (ll t = 1; t < L; t++) if ((__int128)dp * t % L == 1) { dinv = t; break; }
    }
    k = (ll)((__int128)(K % L) * dinv % L);
}

static inline int valAt(ll r, ll k) {
    // 原编号 = (r + k*d) mod n
    ll x = (r + ((__int128)k * D) % N) % N;
    return W[x % M];
}

// 环 r 上的博弈值：F(S) = 剩余集合 S 时 B 的未来总和（A 先动）
static ll solveComp(ll r) {
    ll len = L;
    int full = (1 << len) - 1;
    int mask = 0;
    for (ll k = 0; k < len; k++) if (avail[r][k]) mask |= 1 << k;
    static vector<ll> F;
    F.assign(full + 1, 0);
    // 按 popcount 递增
    vector<int> order;
    order.reserve(full + 1);
    for (int s = 0; s <= full; s++) order.push_back(s);
    // F(s) 只依赖更小的集合 -> 直接按数值递增即可（子集 < 超集）
    for (int s = 0; s <= full; s++) {
        // F(s) = min_{i in s} G(s\{i}, i)
        ll best = LLONG_MAX;
        for (int i = 0; i < len; i++) if (s >> i & 1) {
            int t = s ^ (1 << i);
            ll g = F[t];   // B 跳过
            int nb[2] = { (int)((i + 1) % len), (int)((i - 1 + len) % len) };
            for (int z = 0; z < 2; z++) {
                int j = nb[z];
                if (!(t >> j & 1)) continue;
                ll cand = compVal[r][j] + F[t ^ (1 << j)];
                if (cand > g) g = cand;
            }
            if (g < best) best = g;
        }
        if (best == LLONG_MAX) best = 0;
        F[s] = best;
    }
    return F[mask];
}

int main() {
    if (scanf("%lld %lld %d %d", &N, &D, &M, &Q) != 4) return 0;
    W.resize(M);
    for (int i = 0; i < M; i++) scanf("%d", &W[i]);
    G = gcdll(N, D);
    L = N / G;
    int maxL = (Q == 1 && L <= 20) ? 20 : LIM_L;   // q=1 时子任务 1 允许 L<=20
    if (L > maxL || G > LIM_G) {
        // 朴素版不覆盖该规模：逐行输出 0（占位，保证格式合法）
        for (int i = 0; i < Q; i++) { ll x; if (scanf("%lld", &x) != 1) break; printf("0\n"); }
        return 0;
    }
    compVal.assign(G, vector<int>(L));
    avail.assign(G, vector<char>(L, 1));
    for (ll r = 0; r < G; r++)
        for (ll k = 0; k < L; k++) compVal[r][k] = valAt(r, k);

    vector<ll> cur(G);
    for (ll r = 0; r < G; r++) cur[r] = solveComp(r);
    ll total = 0;
    for (ll r = 0; r < G; r++) total += cur[r];

    for (int qi = 0; qi < Q; qi++) {
        ll x;
        if (scanf("%lld", &x) != 1) return 0;
        ll r, k;
        locate(x, r, k);
        avail[r][k] ^= 1;
        total -= cur[r];
        cur[r] = solveComp(r);
        total += cur[r];
        printf("%lld\n", total);
    }
    return 0;
}
