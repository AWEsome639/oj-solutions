#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    vector<pair<int, int>> v;
    for (int i = 0; i < N; ++i) {
        string s; cin >> s;
        int wins = 0;
        for (char c : s) if (c == 'o') ++wins;
        v.push_back({-wins, i + 1});
    }
    sort(v.begin(), v.end());
    for (int i = 0; i < N; ++i) { if (i) cout << ' '; cout << v[i].second; }
    cout << "\n";
    return 0;
}
