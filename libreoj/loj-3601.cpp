#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, k;
    if (!(cin >> n >> k)) return 0;
    vector<int> first(n + 2, n + 1);
    for (int i = 1; i <= n; i++) {
        int x;
        cin >> x;
        if (first[x] == n + 1) first[x] = i;
    }
    vector<int> pos;
    pos.reserve(n);
    for (int v = 1; v <= n; v++)
        if (first[v] != n + 1) pos.push_back(first[v]);
    if ((int)pos.size() < k) {
        cout << -1 << "\n";
        return 0;
    }
    sort(pos.begin(), pos.end());
    long long ans = 0;
    for (int i = 0; i < k; i++) ans += (long long)pos[i] - (i + 1);
    cout << ans << "\n";
    return 0;
}
