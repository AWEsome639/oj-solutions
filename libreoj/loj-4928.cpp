#include <bits/stdc++.h>
using namespace std;

static long long gcdll(long long a, long long b) {
    while (b) { long long t = a % b; a = b; b = t; }
    return a;
}

int main() {
    int n;
    scanf("%d", &n);
    vector<long long> a(n + 2), pref(n + 2), suff(n + 2);
    for (int i = 1; i <= n; i++) scanf("%lld", &a[i]);
    pref[0] = 0;
    for (int i = 1; i <= n; i++) pref[i] = gcdll(pref[i - 1], a[i]);
    suff[n + 1] = 0;
    for (int i = n; i >= 1; i--) suff[i] = gcdll(suff[i + 1], a[i]);
    long long g = pref[n];
    if (g == 1) { printf("0\n"); return 0; }
    for (int i = 1; i <= n; i++) {
        long long gi = gcdll(pref[i - 1], suff[i + 1]);
        if (gcdll(a[i] + 1, gi) == 1) { printf("1\n"); return 0; }
    }
    printf("2\n");
    return 0;
}
// Time: O(n log max a), Memory: O(n)
