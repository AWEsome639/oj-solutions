#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    long long k;
    if (scanf("%d %lld", &n, &k) != 2) return 0;

    vector<long long> a(n);
    for (int i = 0; i < n; i++) scanf("%lld", &a[i]);

    sort(a.begin(), a.end());

    long long ans = 0;
    // For each element, look for a[i] + k using binary search.
    // Using long long avoids any overflow when adding k.
    for (int i = 0; i < n; i++) {
        long long target = a[i] + k;
        if (binary_search(a.begin() + i + 1, a.end(), target)) ans++;
    }

    printf("%lld\n", ans);
    return 0;
}
