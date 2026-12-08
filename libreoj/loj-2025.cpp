// LOJ 2025 「JLOI / SHOI2016」方
// 答案 = 总正方形数 - 至少含一个坏点的正方形数。
// 后者用容斥：sum_p S(p) - sum_{p<q} S(p,q) + sum_{p<q<r} S(p,q,r) - S(p,q,r,s)。
//   S(p)   = 以 p 为顶点的正方形个数（O(1) 闭式：C1 + C2，C2 由转置对称得到）
//   其余项 = 枚举坏点对，每对最多确定 3 个正方形（2 个"边"、1 个"对角线"），
//            用"字典序最小的坏点对"作代表元去重，得整数系数。
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static const ll MOD = 100000007LL;

// #{U,V>=0 : U<=L1, V<=L2, U+V<=L3}
static inline ll T(ll L1, ll L2, ll L3) {
    if (L1 < 0 || L2 < 0 || L3 < 0) return 0;
    ll res = 0, lo = 0;
    if (L3 - L2 >= 0) {
        ll t = min(L1, L3 - L2);
        res += (t + 1) * (L2 + 1);
        lo = t + 1;
    }
    ll hi = min(L1, L3);
    if (hi >= lo) {
        ll cnt = hi - lo + 1;
        res += cnt * (L3 + 1) - (lo + hi) * cnt / 2;
    }
    return res;
}
// 以 (x,y) 为顶点、按 +90 度方向成形的正方形个数
static inline ll C1(ll N, ll M, ll x, ll y) {
    return T(M - y, y, N - x) + T(N - x, x, M - y) + T(x, N - x, y) + T(y, M - y, x)
           - 4 - min(y, N - x) - min(x, M - y) - min(M - y, N - x) - min(x, y);
}
// 以 (x,y) 为顶点的正方形总数
static inline ll Sp(ll N, ll M, ll x, ll y) {
    return (C1(N, M, x, y) + C1(M, N, y, x)) / 2;
}

// ---------- 坏点哈希表 ----------
static int HB = 1 << 12, HMASK = HB - 1;
static vector<ll> hkey;
static vector<int> hidx;
static void hinit(int K) {
    HB = 1024;
    while (HB < 4 * K + 16) HB <<= 1;
    HMASK = HB - 1;
    hkey.assign(HB, 0);
    hidx.assign(HB, 0);
}
static inline void hins(ll key, int val) {   // 存 key+1
    ll k = key + 1;
    unsigned h = (unsigned)((key * 0x9E3779B97F4A7C15ULL) >> 40) & HMASK;
    while (hkey[h]) { if (hkey[h] == k) { hidx[h] = val; return; } h = (h + 1) & HMASK; }
    hkey[h] = k; hidx[h] = val;
}
// 返回坏点编号，不存在返回 -1
static inline int hqry(ll key) {
    ll k = key + 1;
    unsigned h = (unsigned)((key * 0x9E3779B97F4A7C15ULL) >> 40) & HMASK;
    while (hkey[h]) { if (hkey[h] == k) return hidx[h]; h = (h + 1) & HMASK; }
    return -1;
}

int main() {
    ll N, M;
    int K;
    if (scanf("%lld %lld %d", &N, &M, &K) != 3) return 0;
    vector<ll> px(K), py(K);
    hinit(K);
    for (int i = 0; i < K; i++) {
        scanf("%lld %lld", &px[i], &py[i]);
        hins(px[i] * (M + 1) + py[i], i);
    }
    // 总正方形数
    ll total = 0;
    {
        ll lim = min(N, M);
        for (ll i = 1; i <= lim; i++) {
            total = (total + ((N - i + 1) % MOD) * ((M - i + 1) % MOD) % MOD * (i % MOD)) % MOD;
        }
    }
    // c1 = sum S(p)
    ll c1 = 0;
    for (int i = 0; i < K; i++) c1 += Sp(N, M, px[i], py[i]);
    ll c1m = c1 % MOD;

    ll c2 = 0, c3 = 0, c4 = 0;
    for (int i = 0; i < K; i++) {
        ll x1 = px[i], y1 = py[i];
        for (int j = i + 1; j < K; j++) {
            ll x2 = px[j], y2 = py[j];
            ll dx = x2 - x1, dy = y2 - y1;
            // 两个"边"情形： R(dx,dy)=(-dy,dx)
            for (int s = 0; s < 2; s++) {
                ll rx, ry, sx, sy;
                if (s == 0) { rx = x1 - dy; ry = y1 + dx; sx = x2 - dy; sy = y2 + dx; }
                else        { rx = x1 + dy; ry = y1 - dx; sx = x2 + dy; sy = y2 - dx; }
                if (rx < 0 || rx > N || ry < 0 || ry > M) continue;
                if (sx < 0 || sx > N || sy < 0 || sy > M) continue;
                int ir = hqry(rx * (M + 1) + ry);
                int is = hqry(sx * (M + 1) + sy);
                int d = 2 + (ir >= 0) + (is >= 0);
                c2++;
                bool canon = (ir < 0 || ir > j) && (is < 0 || is > j);
                if (canon) {
                    if (d == 3) c3 += 1;
                    else if (d == 4) { c3 += 4; c4 += 1; }
                }
            }
            // 对角线情形：dx,dy 同奇偶时另两顶点才是格点
            if (((dx & 1) == (dy & 1))) {
                ll rx = (x1 + x2 - dy) / 2, ry = (y1 + y2 + dx) / 2;
                ll sx = (x1 + x2 + dy) / 2, sy = (y1 + y2 - dx) / 2;
                if (!(rx < 0 || rx > N || ry < 0 || ry > M) && !(sx < 0 || sx > N || sy < 0 || sy > M)) {
                    int ir = hqry(rx * (M + 1) + ry);
                    int is = hqry(sx * (M + 1) + sy);
                    int d = 2 + (ir >= 0) + (is >= 0);
                    c2++;
                    bool canon = (ir < 0 || ir > j) && (is < 0 || is > j);
                    if (canon) {
                        if (d == 3) c3 += 1;
                        else if (d == 4) { c3 += 4; c4 += 1; }
                    }
                }
            }
        }
    }
    // 答案 = total - (c1 - c2 + c3 - c4)
    ll bad = ((c1m - c2 % MOD + c3 % MOD - c4 % MOD) % MOD + MOD) % MOD;
    ll ans = ((total - bad) % MOD + MOD) % MOD;
    printf("%lld\n", ans);
    return 0;
}
