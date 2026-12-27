#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int Q;
    cin >> Q;
    vector<pair<int, long long>> queries(Q);
    vector<long long> vals;

    for (int i = 0; i < Q; ++i) {
        int t;
        long long x;
        cin >> t >> x;
        queries[i] = {t, x};
        if (t == 1) vals.push_back(x);
    }

    sort(vals.begin(), vals.end());
    vals.erase(unique(vals.begin(), vals.end()), vals.end());

    int n = (int)vals.size();
    vector<int> bit(n + 1, 0);

    auto add = [&](int idx, int delta) {
        for (; idx <= n; idx += idx & -idx) bit[idx] += delta;
    };

    auto sum = [&](int idx) {
        int res = 0;
        for (; idx > 0; idx -= idx & -idx) res += bit[idx];
        return res;
    };

    for (auto &q : queries) {
        int t = q.first;
        long long x = q.second;
        if (t == 1) {
            int pos = (int)(lower_bound(vals.begin(), vals.end(), x) - vals.begin()) + 1;
            add(pos, 1);
        } else {
            auto it = lower_bound(vals.begin(), vals.end(), x);
            if (it == vals.end() || *it != x) {
                cout << "Data tidak ada\n";
            } else {
                int pos = (int)(it - vals.begin()) + 1;
                int cnt = sum(pos) - sum(pos - 1);
                if (cnt == 0) {
                    cout << "Data tidak ada\n";
                } else {
                    cout << sum(pos) << "\n";
                }
            }
        }
    }

    return 0;
}
