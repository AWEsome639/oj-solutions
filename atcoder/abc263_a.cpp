#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    map<int,int> cnt;
    for (int i = 0; i < 5; ++i) { int x; if (!(cin >> x)) return 0; ++cnt[x]; }
    vector<int> f;
    for (auto &p : cnt) f.push_back(p.second);
    sort(f.begin(), f.end());
    cout << (f.size() == 2 && f[0] == 2 && f[1] == 3 ? "Yes" : "No") << "\n";
    return 0;
}
