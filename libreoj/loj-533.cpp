// LOJ 533 「LibreOJ Round #6」花煎
// 环长 n = 2h。颜色类只能是单点(独立)或一对对径点(i, i+h)(对立)。
// 取 c 对对径点移除后，剩余 2c 段，长度成对相等：prod = (prod g_t)^2，sum g_t = h - c。
// 故 k^2 可达 <=> 存在 c 与 g_t>=0, sum = h-c, prod g_t >= k。
// F(h) = max_c maxprod(c, h-c)（尽量均分，整数），答案 = 2 * min{h : F(h) >= k}。
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef __int128 i128;

static const i128 CAP = (i128)2000000000000000000LL; // 2e18 > 1e18

static inline i128 maxprod(int c, int S) { // c parts, sum S, nonneg ints, max product
    if (c <= 0) return 0;
    int q = S / c, r = S % c;
    i128 res = 1;
    for (int i = 0; i < r; i++) { res *= (q + 1); if (res > CAP) return CAP; }
    for (int i = 0; i < c - r; i++) { res *= q; if (res > CAP) return CAP; if (res == 0) return 0; }
    return res;
}

// ---------------- 快速输入（流式，防大输入截断） ----------------
static char inBuf[1 << 20];
static int inLen = 0, inPos = 0;
inline int gc() {
    if (inPos >= inLen) { inLen = (int)fread(inBuf, 1, sizeof(inBuf), stdin); inPos = 0; if (inLen <= 0) return -1; }
    return inBuf[inPos++];
}
inline unsigned long long readULL() {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9')) c = gc();
    unsigned long long x = 0;
    while (c >= '0' && c <= '9') { x = x * 10ULL + (unsigned long long)(c - '0'); c = gc(); }
    return x;
}

int main() {
    static i128 F[512];
    const int HMAX = 400;
    for (int h = 2; h <= HMAX; h++) {
        i128 best = 0;
        for (int c = 1; c <= h; c++) {
            int S = h - c;
            i128 v = maxprod(c, S);
            if (v > best) best = v;
            if (best >= CAP) break;
        }
        F[h] = best;
    }
    // prefix max for safe binary search (F 实测单调，但仍用前缀 max 保证语义)
    static ll G[512];
    ll run = 0;
    for (int h = 2; h <= HMAX; h++) {
        ll v = (F[h] > CAP) ? (ll)CAP : (ll)F[h];
        if (v > run) run = v;
        G[h] = run;
    }

    int T = (int)readULL();
    string out;
    out.reserve((size_t)T * 5);
    char tmp[24];
    for (int i = 0; i < T; i++) {
        ull k = readULL();
        int lo = 2, hi = HMAX, ans = HMAX;
        while (lo <= hi) {
            int mid = (lo + hi) >> 1;
            if ((ull)G[mid] >= k) { ans = mid; hi = mid - 1; }
            else lo = mid + 1;
        }
        int n = 2 * ans;
        int m = 0;
        if (n == 0) { tmp[m++] = '0'; }
        while (n > 0) { tmp[m++] = (char)('0' + n % 10); n /= 10; }
        while (m > 0) out.push_back(tmp[--m]);
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
