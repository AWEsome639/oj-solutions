#include <bits/stdc++.h>
using namespace std;

int main() {
    int t;
    scanf("%d", &t);
    while(t--) {
        int n;
        scanf("%d", &n);
        vector<long long> a(n);
        for(int i = 0; i < n; ++i) scanf("%lld", &a[i]);
        sort(a.begin(), a.end());
        long long res = LLONG_MAX;
        for(int i = 1; i < n; ++i) res = min(res, a[i] - a[i-1]);
        printf("%lld\n", res);
    }
    return 0;
}