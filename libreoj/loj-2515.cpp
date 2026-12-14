#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n; cin >> n;
    vector<pair<int,int>> a(n);
    for (int i = 0; i < n; i++) { cin >> a[i].first; a[i].second = i + 1; }
    sort(a.begin(), a.end());
    vector<vector<int>> teams;
    vector<int> cur;
    for (int i = 0; i < n; i++) {
        cur.push_back(a[i].second);
        if ((int)cur.size() >= a[i].first) {
            teams.push_back(cur);
            cur.clear();
        }
    }
    if (!cur.empty()) {
        if (teams.empty()) {
            teams.push_back(cur);
        } else {
            priority_queue<pair<int,int>, vector<pair<int,int>>, greater<pair<int,int>>> pq;
            for (size_t i = 0; i < teams.size(); i++) pq.push({(int)teams[i].size(), (int)i});
            for (int id : cur) {
                auto p = pq.top(); pq.pop();
                teams[p.second].push_back(id);
                pq.push({p.first + 1, p.second});
            }
        }
    }
    cout << teams.size() << '\n';
    for (const auto &t : teams) {
        cout << t.size();
        for (int id : t) cout << ' ' << id;
        cout << '\n';
    }
    return 0;
}
// Time: O(n log n), Memory: O(n)
