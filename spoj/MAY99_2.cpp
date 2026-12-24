#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long ull;
typedef __uint128_t u128;
int main() {
    int t;
    if (scanf("%d", &t) != 1) return 0;
    const char mp[5] = {'m', 'a', 'n', 'k', 'u'};
    string out;
    while (t--) {
        ull n;
        scanf("%llu", &n);
        u128 totalPrev = 0, totalLen = 5;
        int L = 1;
        while ((u128)n > totalPrev + totalLen) {
            totalPrev += totalLen;
            totalLen *= 5;
            ++L;
        }
        u128 p = (u128)n - totalPrev - 1; // 0-based rank within length L
        string res(L, 'm');
        for (int pos = L - 1; pos >= 0; --pos) {
            int d = (int)(p % 5);
            p /= 5;
            res[pos] = mp[d];
        }
        out += res;
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
