// UOJ #627 【统一省选2021 B卷】取模
// 标准 IO；题意：n 个正整数中选三个互不相同的下标 i,j,k，最大化 (a_i+a_j) mod a_k。
// 做法：按“模数”从大到小枚举不同的 a_k，每个模数用 O(n log n) 求最大余数；余数 < m，
//       故当 m-1 <= ans 时所有更小模数都不可能更优，立即停止。
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>
#include <algorithm>

using namespace std;
typedef long long ll;

static char *inBuf = NULL;
static size_t inLen = 0;

static void readAll() {
    size_t cap = 1 << 22, len = 0;
    char *p = (char *)malloc(cap);
    for (;;) {
        if (len == cap) { cap <<= 1; p = (char *)realloc(p, cap); }
        size_t r = fread(p + len, 1, cap - len, stdin);
        if (r == 0) break;
        len += r;
    }
    inBuf = p; inLen = len;
}

static size_t inPos = 0;
static inline ll nextInt() {
    while (inPos < inLen && (inBuf[inPos] < '0' || inBuf[inPos] > '9') && inBuf[inPos] != '-') inPos++;
    bool neg = false;
    if (inPos < inLen && inBuf[inPos] == '-') { neg = true; inPos++; }
    ll x = 0;
    while (inPos < inLen && inBuf[inPos] >= '0' && inBuf[inPos] <= '9') { x = x * 10 + (inBuf[inPos] - '0'); inPos++; }
    return neg ? -x : x;
}

int main() {
    readAll();
    if (inLen == 0) return 0;
    int n = (int)nextInt();
    vector<ll> a(n);
    for (int i = 0; i < n; i++) a[i] = nextInt();
    sort(a.begin(), a.end());
    if (n < 3) { printf("0\n"); return 0; }   // 题面保证 n>=3，此处仅防御

    const ll M = a[n - 1];
    ll ans = 0;

    // 不同取值（升序）
    vector<ll> dv;
    dv.reserve(n);
    for (int i = 0; i < n; i++) if (i == 0 || a[i] != a[i - 1]) dv.push_back(a[i]);

    vector<ll> r(n);              // 余数数组（有效长度 n-1）
    const int sz = n - 1;

    for (int di = (int)dv.size() - 1; di >= 0; di--) {
        const ll m = dv[di];
        if (m - 1 <= ans) break;              // 余数 <= m-1，更小模数无望
        // 模数下标 k 与两个加数不同 => 可用多重集 = A 去掉一个值为 m 的元素
        int skip = (int)(lower_bound(a.begin(), a.end(), m) - a.begin());
        int cnt = 0;
        for (int i = 0; i < n; i++) {
            if (i == skip) continue;
            r[cnt++] = a[i] % m;
        }
        sort(r.begin(), r.begin() + sz);
        // 余数 = (x+y) mod m，且 0 <= x,y < m => x+y < 2m
        // 1) x+y >= m：余数 = x+y-m，最大即最大两数之和（若 >= m）
        // 2) x+y <  m：余数 = x+y，最大即 <= m-1 的最大两数之和（双指针）
        ll best = 0;
        ll top = r[sz - 1] + r[sz - 2];
        best = (top >= m) ? (top - m) : top;
        int i2 = 0, j2 = sz - 1;
        while (i2 < j2) {
            ll s = r[i2] + r[j2];
            if (s <= m - 1) { if (s > best) best = s; i2++; }
            else j2--;
        }
        if (best > ans) ans = best;
        if (ans == M - 1) break;              // 理论最大值
    }
    printf("%lld\n", ans);
    return 0;
}
