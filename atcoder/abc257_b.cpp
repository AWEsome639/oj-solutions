#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, K, Q;
    if (!(cin >> N >> K >> Q)) return 0;
    vector<int> a(K);
    for (int i = 0; i < K; ++i) cin >> a[i];
    while (Q--) {
        int l; cin >> l; --l;
        if (a[l] == N) continue;
        if (l + 1 < K && a[l + 1] == a[l] + 1) continue;
        ++a[l];
    }
    for (int i = 0; i < K; ++i) { if (i) cout << ' '; cout << a[i]; }
    cout << "\n";
    return 0;
}
