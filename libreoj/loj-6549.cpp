#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    string s;
    cin >> s;
    int n = (int)s.size();
    uint64_t mask = 0;
    for (int i = 0; i < n; i++) if (s[i] == '1') mask |= 1ULL << i;
    uint64_t full = (n == 64) ? ~0ULL : ((1ULL << n) - 1);
    if (mask == 0) { cout << -1 << "\n"; return 0; }
    if (!(mask & 1ULL)) { cout << -1 << "\n"; return 0; }
    if (mask == full) { cout << 0 << "\n"; return 0; }

    unordered_set<uint64_t> vis;
    queue<pair<uint64_t, int>> q;
    q.push({mask, 0});
    vis.insert(mask);
    while (!q.empty()) {
        uint64_t cur = q.front().first;
        int d = q.front().second; q.pop();
        for (int k = 1; k < n; k++) {
            uint64_t nxt = cur | ((cur << k) & full);
            if (nxt == cur) continue;
            if (nxt == full) { cout << d + 1 << "\n"; return 0; }
            if (!vis.count(nxt)) {
                vis.insert(nxt);
                q.push({nxt, d + 1});
            }
        }
    }
    cout << -1 << "\n";
    return 0;
}
// Time: O(states * n), Memory: O(states)
