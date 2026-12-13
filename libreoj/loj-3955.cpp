#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m, x;
    cin >> n >> m >> x;
    vector<pair<int, int>> seg(m);
    for (int i = 0; i < m; i++) cin >> seg[i].first >> seg[i].second;

    sort(seg.begin(), seg.end());
    vector<pair<int, int>> merged;
    for (auto& s : seg) {
        if (merged.empty() || s.first > merged.back().second) {
            merged.push_back(s);
        } else {
            merged.back().second = max(merged.back().second, s.second);
        }
    }
    int L = x, R = x;
    for (auto& b : merged) {
        if (b.first <= x && x <= b.second) {
            L = b.first;
            R = b.second;
            break;
        }
    }

    vector<int> ans;
    for (auto& s : seg) {
        int l = s.first, r = s.second;
        if (l < x && r >= L) ans.push_back(l);
        if (r > x && l <= R) ans.push_back(r);
    }
    sort(ans.begin(), ans.end());
    ans.erase(unique(ans.begin(), ans.end()), ans.end());
    for (size_t i = 0; i < ans.size(); i++) {
        cout << ans[i] << (i + 1 == ans.size() ? "\n" : " ");
    }
    if (ans.empty()) cout << "\n";
    return 0;
}
// Time: O(m log m), Memory: O(m)
