#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    vector<long long> A(n), B(n);
    for (int i = 0; i < n; i++) scanf("%lld %lld", &A[i], &B[i]);
    vector<int> ord(n);
    iota(ord.begin(), ord.end(), 0);
    sort(ord.begin(), ord.end(), [&](int x, int y) { return B[x] < B[y]; });
    vector<long long> sb(n + 1, 0);
    for (int i = 0; i < n; i++) sb[i + 1] = sb[i] + B[ord[i]];
    const long long INF = (long long)4e18;
    vector<long long> pref(n + 1, INF);
    long long cur = INF;
    for (int i = 0; i < n; i++) {
        long long d = A[ord[i]] - B[ord[i]];
        if (d < cur) cur = d;
        pref[i + 1] = cur;
    }
    vector<long long> suf(n + 1, INF);
    for (int i = n - 1; i >= 0; i--) suf[i] = min(suf[i + 1], A[ord[i]]);
    for (int k = 1; k <= n; k++) {
        long long c1 = sb[k] + pref[k];
        long long c2 = sb[k - 1] + suf[k - 1];
        printf("%lld\n", min(c1, c2));
    }
    return 0;
}
