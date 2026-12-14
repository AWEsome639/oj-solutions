#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<int> p(n + 1);
    for (int i = 1; i <= n; ++i) cin >> p[i];

    vector<int> f(n + 1, 0);
    vector<int> tails;
    int L = 0;
    for (int i = 1; i <= n; ++i) {
        int pos = lower_bound(tails.begin(), tails.end(), p[i]) - tails.begin();
        f[i] = pos + 1;
        if (pos == (int)tails.size()) tails.push_back(p[i]);
        else tails[pos] = p[i];
        L = max(L, f[i]);
    }

    vector<vector<int>> level(L + 1);
    for (int i = 1; i <= n; ++i) level[f[i]].push_back(i);

    vector<vector<int>> chains;
    for (int i : level[1]) chains.push_back({i});

    for (int l = 2; l <= L; ++l) {
        vector<int> ids;
        for (int j = 0; j < (int)chains.size(); ++j) ids.push_back(j);
        sort(ids.begin(), ids.end(), [&](int a, int b) {
            return p[chains[a].back()] < p[chains[b].back()];
        });
        vector<int> nodes = level[l];
        sort(nodes.begin(), nodes.end(), [&](int a, int b) {
            return p[a] < p[b];
        });
        vector<vector<int>> next;
        int j = 0;
        for (int id : ids) {
            int end = p[chains[id].back()];
            while (j < (int)nodes.size() && p[nodes[j]] <= end) ++j;
            if (j < (int)nodes.size()) {
                chains[id].push_back(nodes[j]);
                next.push_back(move(chains[id]));
                ++j;
            }
        }
        chains = move(next);
    }

    cout << chains.size() << ' ' << L << '\n';
    for (auto &ch : chains) {
        for (int i = 0; i < (int)ch.size(); ++i) {
            cout << ch[i] << (i + 1 == (int)ch.size() ? '\n' : ' ');
        }
    }
    return 0;
}
// Time: O(n log n), Memory: O(n)
