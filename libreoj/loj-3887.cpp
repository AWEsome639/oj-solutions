#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        vector<int> a(n);
        vector<int> vals;
        for (int i = 0; i < n; ++i) {
            cin >> a[i];
            vals.push_back(a[i]);
        }
        sort(vals.begin(), vals.end());
        vals.erase(unique(vals.begin(), vals.end()), vals.end());
        for (int i = 0; i < n; ++i)
            a[i] = lower_bound(vals.begin(), vals.end(), a[i]) - vals.begin();

        unordered_map<int, unordered_map<int,int>> dpLast;
        unordered_map<int, vector<pair<int,int>>> top2;
        unordered_map<int,int> lastPos;
        vector<pair<int,int>> order;
        int ans = 1;

        for (int i = 0; i < n; ++i) {
            int y = a[i];
            vector<int> cand;
            for (int j = (int)order.size() - 1; j >= 0 && (int)cand.size() < 5; --j) {
                int pos = order[j].first, v = order[j].second;
                if (lastPos.count(v) && lastPos[v] == pos && v != y) cand.push_back(v);
            }
            for (int x : cand) {
                int best = 2;
                auto it = top2.find(x);
                if (it != top2.end()) {
                    for (const auto& e : it->second) {
                        int ln = e.first, z = e.second;
                        if (z != y && ln + 1 > best) best = ln + 1;
                    }
                }
                int &cur = dpLast[y][x];
                if (best > cur) {
                    cur = best;
                    vector<pair<int,int>> &lst = top2[y];
                    lst.push_back(make_pair(best, x));
                    sort(lst.begin(), lst.end(), [](const pair<int,int>& p, const pair<int,int>& q) {
                        return p.first > q.first;
                    });
                    if ((int)lst.size() > 2) lst.resize(2);
                }
                ans = max(ans, best);
            }
            lastPos[y] = i;
            order.push_back(make_pair(i, y));
        }
        cout << ans << "\n";
    }
    return 0;
}
// Time: O(n*25), Memory: O(n)
