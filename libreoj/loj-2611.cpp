// LOJ 2611 「NOIP2013」积木大赛
// 答案 = sum_{i=1..n} max(0, h_i - h_{i-1}), h_0 = 0
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    long long ans = 0;
    int prev = 0;
    for (int i = 0; i < n; ++i) {
        int h;
        if (scanf("%d", &h) != 1) h = 0;
        if (h > prev) ans += (long long)h - prev;
        prev = h;
    }
    printf("%lld\n", ans);
    return 0;
}
