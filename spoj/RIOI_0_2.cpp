#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        unordered_map<string, int> cnt;
        string s;
        for (int i = 0; i < n; ++i) {
            cin >> s;
            ++cnt[s];
        }
        int ans = 0;
        for (const auto& p : cnt) {
            if (p.second == 1) ++ans;
        }
        cout << ans << '\n';
    }
    return 0;
}
