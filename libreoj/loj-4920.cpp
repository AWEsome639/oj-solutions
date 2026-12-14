#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

static vector<int> zfunc(const vector<int>& a) {
    int n = (int)a.size();
    vector<int> z(n, 0);
    z[0] = n;
    int l = 0, r = 0;
    for (int i = 1; i < n; i++) {
        if (i < r) z[i] = min(r - i, z[i - l]);
        while (i + z[i] < n && a[z[i]] == a[i + z[i]]) z[i]++;
        if (i + z[i] > r) { l = i; r = i + z[i]; }
    }
    return z;
}

static void analyze(const vector<int>& a, vector<char>& ach0, vector<char>& ach1) {
    int n = (int)a.size();
    vector<int> p(n + 1, 0);
    for (int i = 0; i < n; i++) p[i + 1] = p[i] ^ a[i];
    vector<int> z = zfunc(a);
    ach0.assign(n + 1, 0);
    ach1.assign(n + 1, 0);
    for (int L = 1; L <= n; L++) {
        bool allEqual = (L == n) || (z[L] >= n - L);
        if (allEqual) {
            if (p[L] == 0) ach0[L] = 1; else ach1[L] = 1;
        } else {
            ach0[L] = 1;
            ach1[L] = 1;
        }
    }
}

int main() {
    int q;
    scanf("%d", &q);
    while (q--) {
        int n, m;
        scanf("%d %d", &n, &m);
        vector<int> A(n), B(m);
        for (int i = 0; i < n; i++) { ll x; scanf("%lld", &x); A[i] = (int)(x & 1); }
        for (int i = 0; i < m; i++) { ll x; scanf("%lld", &x); B[i] = (int)(x & 1); }
        vector<char> a0, a1, b0, b1;
        analyze(A, a0, a1);
        analyze(B, b0, b1);
        int ans = 0, lim = min(n, m);
        for (int L = 1; L <= lim; L++) {
            if ((a0[L] && b0[L]) || (a1[L] && b1[L])) ans = L;
        }
        printf("%d\n", ans);
    }
    return 0;
}
// Time: O(n+m), Memory: O(n+m)
