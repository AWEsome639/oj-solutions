#include <bits/stdc++.h>
using namespace std;

// CEOI2015 Calvinball: lex rank of a restricted growth string (RGS).
// H(m,r): number of RGS continuations of length r when current max label is m.
// H(m,0)=1, H(m,r)=m*H(m,r-1)+H(m+1,r-1).

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<int> a(n + 1);
    for (int i = 1; i <= n; ++i) cin >> a[i];

    const long long MOD = 1000007LL;

    // query: at position i, m = prefix max before i, rem = n-i.
    vector<vector<int>> bucket(n + 1);
    vector<int> qm(n + 1, 0);
    vector<long long> hval(n + 1, 0);
    int pm = 0;
    for (int i = 1; i <= n; ++i) {
        int rem = n - i;
        bucket[rem].push_back(i);
        qm[i] = pm;
        pm = max(pm, a[i]);
    }

    vector<long long> h(n + 2, 1), g(n + 2, 1);
    // h corresponds to rem = 0
    for (int i : bucket[0]) hval[i] = h[qm[i]];

    for (int r = 1; r <= n; ++r) {
        for (int m = 1; m <= n - r + 1; ++m) {
            g[m] = ((long long)m * h[m] + h[m + 1]) % MOD;
        }
        h.swap(g);
        for (int i : bucket[r]) hval[i] = h[qm[i]];
    }

    long long rank = 1;
    pm = 0;
    for (int i = 1; i <= n; ++i) {
        int smaller = min(a[i] - 1, pm); // old labels smaller than a[i]
        rank = (rank + (long long)smaller * hval[i]) % MOD;
        pm = max(pm, a[i]);
    }
    cout << rank << "\n";
    return 0;
}
// Time: O(n^2), Memory: O(n)
