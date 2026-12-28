#include <bits/stdc++.h>
using namespace std;

static bool inside(vector<long double> a, int n) {
    long double maxc = 0.0L;
    for (int i = 0; i <= n; ++i) {
        if (fabsl(a[i]) > maxc) maxc = fabsl(a[i]);
    }
    if (maxc > 0.0L) {
        for (int i = 0; i <= n; ++i) a[i] /= maxc;
    }
    while (n > 0) {
        if (fabsl(a[0]) >= fabsl(a[n]) - 1e-12L) return false;
        vector<long double> b(n);
        for (int i = 1; i <= n; ++i) {
            b[i-1] = a[n] * a[i] - a[0] * a[n-i];
        }
        a = move(b);
        --n;
        maxc = 0.0L;
        for (int i = 0; i <= n; ++i) {
            if (fabsl(a[i]) > maxc) maxc = fabsl(a[i]);
        }
        if (maxc > 0.0L) {
            for (int i = 0; i <= n; ++i) a[i] /= maxc;
        }
    }
    return true;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int m;
    cin >> m;
    while (m--) {
        int k;
        cin >> k;
        vector<long double> a(k+1);
        for (int i = 0; i <= k; ++i) cin >> a[i];
        cout << (inside(move(a), k) ? 1 : 0) << '\n';
    }
    return 0;
}
