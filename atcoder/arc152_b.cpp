#include <bits/stdc++.h>
using namespace std;
int main() {
    int n;
    long long L;
    if (scanf("%d %lld", &n, &L) != 2) return 0;
    vector<long long> a(n);
    for (int i = 0; i < n; i++) scanf("%lld", &a[i]);
    int i = 0, j = n - 1;
    long long best = LLONG_MAX;
    while (i <= j) {
        long long s = a[i] + a[j];
        long long d = s > L ? s - L : L - s;
        if (d < best) best = d;
        if (s < L) i++; else j--;
    }
    printf("%lld\n", 2 * (L + best));
    return 0;
}
