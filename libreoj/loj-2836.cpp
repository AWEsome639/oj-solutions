// LOJ 2836 「JOISC 2018 Day 2」最差记者 3 (最悪の記者 3)
// 结论(可归纳证明): 令 K_0 = 1, K_i = K_{i-1} * ceil(D_i / K_{i-1}) (取最小的 K_{i-1} 的倍数且 >= D_i),
// 则时刻 T 第 i 个人的位置 p_i(T) = K_i * floor(T/K_i) - i (i=0 为旗手, p_0=T, 即 K_0=1).
// 证明要点: 旗手每人只在 K_i 的倍数时刻跳跃; p_i 每次跳到 p_{i-1}-1, 且保持间隔 >=1,
//   p_{i-1} 每经过 K_{i-1} 时间前进 K_{i-1}, 故间隔从 1 涨到 D_i+1 需 ceil(D_i/K_{i-1}) 个周期.
// p_i(T) 关于 i 严格递减 => 每个询问二分出"最后一个 >= x 的人", 答案 = cnt(L) - cnt(R+1).
// K 增长很快, 截断到 2e9+1 (> max T = 1e9) 后所有后面的人位置就是 -i, 不影响答案.
// 复杂度 O((N + Q log N)).
#include <cstdio>
#include <vector>
#include <string>
#include <algorithm>

typedef long long ll;
const ll CAP = 2000000001LL;

static inline int readInt() {
    int c = getchar_unlocked();
    while (c != '-' && (c < '0' || c > '9')) c = getchar_unlocked();
    int sgn = 1;
    if (c == '-') { sgn = -1; c = getchar_unlocked(); }
    int x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = getchar_unlocked(); }
    return x * sgn;
}

int main() {
    int n = readInt(), q = readInt();
    std::vector<ll> K(n + 1);
    K[0] = 1;
    for (int i = 1; i <= n; ++i) {
        ll D = readInt();
        ll k0 = K[i - 1];
        if (k0 >= CAP) { K[i] = CAP; continue; }
        ll m = (D + k0 - 1) / k0;                 // ceil(D/k0) >= 1
        if (m > CAP / k0) K[i] = CAP;
        else { ll v = k0 * m; K[i] = (v > CAP ? CAP : v); }
    }
    std::string out;
    out.reserve((size_t)q * 8);
    char buf[32];
    for (int qi = 0; qi < q; ++qi) {
        ll T = readInt(), L = readInt(), R = readInt();
        // cnt(x) = # i in [0,n] with p_i(T) >= x ; 答案 = cnt(L) - cnt(R+1)
        ll hiX = R + 1;
        auto cnt = [&](ll x) -> int {
            if (T < x) return 0;                  // 旗手 p_0 = T < x
            int lo = 0, hi = n, res = 0;
            while (lo <= hi) {
                int mid = (lo + hi) >> 1;
                ll ki = K[mid];
                ll p = (ki <= T) ? (T / ki) * ki - mid : -mid;
                if (p >= x) { res = mid + 1; lo = mid + 1; }
                else hi = mid - 1;
            }
            return res;
        };
        int a1 = cnt(L), a2 = cnt(hiX);
        int val = a1 - a2;
        int len = snprintf(buf, sizeof(buf), "%d\n", val);
        out.append(buf, len);
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
