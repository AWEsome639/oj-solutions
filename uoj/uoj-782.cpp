// UOJ #782 新年的搜索记录
// f(S) = S + g(S)，g(S) 为 S 的字典序最大后缀。求 f^k(S) 各字符出现次数 mod 998244353。
//
// 记 T = g(S) = S[p..]，则 g(S+T) = g(T+T)。
// 令 T_0 = T, T_{i+1} = g(T_i + T_i)，则 f^k(S) = S + T_0 + T_1 + ... + T_{k-1}。
//
// 长度与结构（对 T_0 与 T_1 的 O(n) 最大后缀计算即可判定）：
//   1) 若 |g(T_0+T_0)| = 2|T_0|，则 g(T_0^2) = T_0^2，且之后每步都翻倍：T_i = T_0^{2^i}；
//   2) 否则设 q = 2|T_0| - |g(T_0^2)| (0 < q < |T_0|)，令 P = T_0[q..]，
//      则 T_0^2 的最大后缀恰是 P + T_0，且之后恒为 T_{i+1} = P + T_i，即 T_i = P^i + T_0。
// 于是答案为 counts(S) + sum_{i<k} counts(T_i)，分两类用等比/等差闭式求出。
#include <cstdio>
#include <cstring>
#include <string>
#include <algorithm>

typedef long long ll;
static const ll MOD = 998244353;

// Crochemore 最大后缀：返回字典序最大后缀的起始下标，O(n)
static int maxSuffixPos(const char *s, int n) {
    int i = 0, j = 1, k = 0;
    while (j + k < n) {
        char a = s[i + k], b = s[j + k];
        if (a == b) { ++k; continue; }
        if (a < b) {
            int ni = i + k + 1;
            i = (ni > j) ? ni : j;
            j = i + 1;
        } else {
            j = j + k + 1;
        }
        k = 0;
    }
    return i;
}

static ll pw(ll b, ll e) {
    ll r = 1 % MOD;
    b %= MOD;
    while (e > 0) {
        if (e & 1) r = r * b % MOD;
        b = b * b % MOD;
        e >>= 1;
    }
    return r;
}

int main() {
    static char buf[600005];
    if (scanf("%s", buf) != 1) return 0;
    int n = (int)strlen(buf);
    ll k = 0;
    if (scanf("%lld", &k) != 1) return 0;

    std::string S(buf, buf + n);
    int p = maxSuffixPos(buf, n);
    std::string T = S.substr(p);
    int m = (int)T.size();

    std::string D = T + T;
    int p1 = maxSuffixPos(D.c_str(), 2 * m);
    int len1 = 2 * m - p1;

    ll cntS[26] = {0}, cntT[26] = {0}, cntP[26] = {0};
    for (int i = 0; i < n; ++i) cntS[S[i] - 'a']++;
    for (int i = 0; i < m; ++i) cntT[T[i] - 'a']++;

    if (len1 == 2 * m) {
        // T_i = T^{2^i}：sum_{i<k} 2^i = 2^k - 1
        ll f = (pw(2, k) - 1 + MOD) % MOD;
        for (int c = 0; c < 26; ++c)
            cntS[c] = (cntS[c] + cntT[c] % MOD * f) % MOD;
    } else {
        // T_i = P^i + T，P = T[p1..]
        for (int i = p1; i < m; ++i) cntP[T[i] - 'a']++;
        ll c1 = k % MOD;
        ll inv2 = (MOD + 1) / 2;
        ll c2 = (k % MOD) * ((k - 1) % MOD) % MOD * inv2 % MOD;
        for (int c = 0; c < 26; ++c) {
            cntS[c] = (cntS[c] + cntT[c] % MOD * c1 + cntP[c] * c2) % MOD;
        }
    }

    for (int c = 0; c < 26; ++c)
        printf("%lld%c", cntS[c] % MOD, c == 25 ? '\n' : ' ');
    return 0;
}
