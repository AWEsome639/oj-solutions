#include <bits/stdc++.h>
using namespace std;
typedef long long i64;
static const i64 MOD = 998244353;

// count palindromes X of length N with X <= S (lexicographic order), modulo 998244353
// A palindrome of length n is uniquely determined by its first ceil(n/2) characters.

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    static char buf[1000005];
    while (T--) {
        int n;
        scanf("%d %s", &n, buf);
        string s(buf, n);
        int h = (n + 1) / 2;
        i64 rank = 0;
        for (int i = 0; i < h; i++) rank = (rank * 26 + (s[i] - 'A')) % MOD;
        string left = s.substr(0, h);
        string pal = left;
        for (int i = 0; i < n / 2; i++) pal.push_back(left[n / 2 - 1 - i]);
        i64 ans = rank;
        if (pal <= s) ans = (ans + 1) % MOD;
        printf("%lld\n", ans);
    }
    return 0;
}
