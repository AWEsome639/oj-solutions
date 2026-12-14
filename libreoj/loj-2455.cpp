#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    vector<int> k(n);
    for (int i = 0; i < n; ++i) scanf("%d", &k[i]);
    sort(k.begin(), k.end());

    /* f = best (current player - opponent) on the current prefix */
    long long f = 0;
    for (int i = 0; i < n; ++i) {
        long long cand = (long long)k[i] - f;
        if (cand > f) f = cand;
    }
    printf("%lld\n", f);
    return 0;
}
