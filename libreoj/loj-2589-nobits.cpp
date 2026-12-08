// LOJ-2589 「NOIP2009」Hankson 的趣味题
// 求满足 gcd(x,a0)=a1 且 lcm(x,b0)=b1 的正整数 x 的个数。a0,a1,b0,b1 <= 2e9，n <= 2000。
// 关键：由 gcd(x,a0)=a1 得 a1|x；由 lcm(x,b0)=b1 得 x|b1。故只需枚举 b1 的约数逐一校验。
#include <cstdio>
#include <cstring>
#include <cmath>
#include <cstdlib>
#include <vector>
#include <string>
#include <algorithm>
#include <map>
#include <set>
#include <queue>
#include <iostream>
using namespace std;
typedef long long ll;
ll gcd_(ll a, ll b) { while (b) { ll t = a % b; a = b; b = t; } return a; }
int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    while (n--) {
        ll a0, a1, b0, b1;
        scanf("%lld %lld %lld %lld", &a0, &a1, &b0, &b1);
        int cnt = 0;
        for (ll d = 1; d * d <= b1; d++) {
            if (b1 % d) continue;
            ll cand[2] = {d, b1 / d};
            for (int k = 0; k < 2; k++) {
                ll x = cand[k];
                if (k == 1 && cand[1] == cand[0]) break;      // 完全平方数去重
                if (x % a1) continue;                          // 必须 a1 | x
                if (gcd_(x, a0) != a1) continue;
                ll g = gcd_(x, b0);
                if ((ll)((__int128)x / g * b0) != b1) continue; // lcm(x,b0)==b1
                cnt++;
            }
        }
        printf("%d\n", cnt);
    }
    return 0;
}
