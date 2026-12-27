#include <bits/stdc++.h>
using namespace std;

// AE1B - Piles of Boxes (actually tables and screws)
int main() {
    int n, k, s;
    cin >> n >> k >> s;
    vector<int> a(n);
    for (int i = 0; i < n; ++i) cin >> a[i];
    int need = k * s;
    sort(a.rbegin(), a.rend()); // sort descending
    int sum = 0, cnt = 0;
    for (int i = 0; i < n; ++i) {
        sum += a[i];
        ++cnt;
        if (sum >= need) break;
    }
    cout << cnt << endl;
    return 0;
}
