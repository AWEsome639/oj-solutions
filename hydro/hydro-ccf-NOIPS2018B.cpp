#include <bits/stdc++.h>
using namespace std;

// Function to compute the minimal size of equivalent currency system
int minimal_currency_system(vector<int>& a) {
    int n = a.size();
    sort(a.begin(), a.end()); // Sort denominations ascending
    int maxA = a.back();
    // For safety, set limit a bit higher than maxA
    int lim = maxA + 1;
    // For larger n, we need to cover up to maxA, but for completeness, up to 25000*2 is enough
    lim = min(lim, 25000 * 2 + 10);
    vector<bool> f(lim, false); // f[x]: can x be represented
    f[0] = true;
    int m = 0;
    for (int i = 0; i < n; ++i) {
        int coin = a[i];
        if (f[coin]) continue; // coin is redundant
        ++m;
        // Update f[] using this coin
        for (int j = coin; j < lim; ++j) {
            if (f[j - coin]) f[j] = true;
        }
    }
    return m;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    // Read from money.in, write to money.out
    int T;
    cin >> T;
    while (T--) {
        int n;
        cin >> n;
        vector<int> a(n);
        for (int i = 0; i < n; ++i) cin >> a[i];
        cout << minimal_currency_system(a) << '\n';
    }
    return 0;
}
