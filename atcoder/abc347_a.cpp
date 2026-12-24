#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, K;
    if (!(cin >> N >> K)) return 0;
    vector<int> res;
    for (int i = 0; i < N; ++i) { int a; cin >> a; if (a % K == 0) res.push_back(a / K); }
    for (int i = 0; i < (int)res.size(); ++i) { if (i) cout << ' '; cout << res[i]; }
    cout << "\n";
    return 0;
}
