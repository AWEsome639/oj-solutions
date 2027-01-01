#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    long long ans = 0;
    for (int i = 1; i <= n; i++) {
        int v;
        scanf("%d", &v);
        ans += (long long)llabs((long long)v - (long long)i);
    }
    printf("%lld\n", ans / 2);
    return 0;
}
