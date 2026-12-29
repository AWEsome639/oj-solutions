#include <bits/stdc++.h>
using namespace std;
// LOJ 6350 Combinatorial Number Problem
// Split x into exactly k distinct binomial coefficients C(n,m), 0<=m<=n<=x.
// Construction: C(x-k+1,1) + sum_{i=1}^{k-1} C(i,0) = (x-k+1) + (k-1) = x.
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    long long x, k;
    cin >> x >> k;
    cout << x - k + 1 << " " << 1 << "\n";
    for (long long i = 1; i <= k - 1; ++i) {
        cout << i << " " << 0 << "\n";
    }
    return 0;
}
