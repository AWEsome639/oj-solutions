#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    if (!(cin >> n)) return 0;
    map<int, int> cc;
    for (int i = 0; i < n; i++) {
        int x;
        cin >> x;
        cc[x]++;
    }
    vector<long long> f(n + 2, 0);
    for (map<int, int>::iterator it = cc.begin(); it != cc.end(); ++it)
        f[it->second]++;
    for (int t = n; t >= 1; t--) f[t] += f[t + 1];
    for (int k = 1; k <= n; k++) {
        long long S = 0;
        for (int j = k; j <= n; j += k) S += f[j];
        cout << S * k;
        cout << (k == n ? "\n" : " ");
    }
    return 0;
}
