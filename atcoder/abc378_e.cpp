#include <bits/stdc++.h>
using namespace std;

// ABC378 E - Mod Sigma Problem
// sum over subarrays of (subarray sum mod M).
// With prefix sums P_i = (A_1+...+A_i) mod M:
//   ((P_r - P_{l-1}) mod M) = P_r - P_{l-1} + M * [P_{l-1} > P_r]
// so the answer is sum_r ( r*P_r - sum_{l'<r} P_{l'} + M * #{l'<r : P_{l'} > P_r} ).
// A Fenwick tree over the M possible prefix values answers the counts.

typedef long long ll;

struct BIT {
    int n;
    vector<int> t;
    void init(int n_) { n = n_ + 2; t.assign(n + 1, 0); }
    void add(int i, int v) { for (i++; i <= n; i += i & -i) t[i] += v; }
    int sum(int i) {  // count of entries with value <= i
        int s = 0;
        for (i++; i > 0; i -= i & -i) s += t[i];
        return s;
    }
};

int main() {
    int n;
    ll M;
    if (scanf("%d %lld", &n, &M) != 2) return 0;
    BIT bit;
    bit.init((int)M);
    ll ans = 0, prefSum = 0;
    int P = 0;
    bit.add(0, 1);          // P_0 = 0 is available for l' = 0
    for (int r = 1; r <= n; r++) {
        ll a;
        scanf("%lld", &a);
        P = (int)(((ll)P + a % M) % M);
        ll lessOrEqual = bit.sum(P);
        ll greaterCount = (ll)r - lessOrEqual;
        ans += (ll)r * P - prefSum + M * greaterCount;
        prefSum += P;
        bit.add(P, 1);
    }
    printf("%lld\n", ans);
    return 0;
}
