#include <bits/stdc++.h>
using namespace std;

int main() {
    string s;
    if (!(cin >> s)) return 0;
    int n = (int)s.size();

    // Count books sharing each magic attribute (letters A..Z).
    int cnt[26] = {0};
    for (int i = 0; i < n; i++) cnt[s[i] - 'A']++;
    int kinds = 0;
    for (int c = 0; c < 26; c++) if (cnt[c] > 0) kinds++;

    // pre[m] = 1 + 1/2 + ... + 1/m
    vector<double> pre(n + 2, 0.0);
    for (int m = 1; m <= n; m++) pre[m] = pre[m - 1] + 1.0 / (double)m;

    // Every p[a][b] is in (0,1] and all n*n of them sum to n*n, so all are 1.
    // A group is a maximal set of books sharing one attribute, of size sz.
    // With H(sz) = sum_{m=n-sz+1}^{n-1} 1/m and
    // h(sz) = -(n-1)*(sz-1-(n-sz)*H(sz)),
    // the potential F = sum over groups h(sz) drops by exactly 1 per operation,
    // and h(n) = -(n-1)*(n-1) for the final single group, thus
    // E = sum over groups h(sz) - h(n)
    //   = (n-1) * ( (kinds-1) + sum over groups (n-sz)*H(sz) ).
    double tot = (double)(kinds - 1);
    for (int c = 0; c < 26; c++) {
        int sz = cnt[c];
        if (sz == 0) continue;
        double H = (sz >= 2) ? (pre[n - 1] - pre[n - sz]) : 0.0;
        tot += (double)(n - sz) * H;
    }
    double ans = (double)(n - 1) * tot;
    if (n == 1) ans = 0.0;
    printf("%.1f\n", ans);
    return 0;
}
