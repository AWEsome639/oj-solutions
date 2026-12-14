#include <bits/stdc++.h>
using namespace std;

struct Event { char t; int x; long long y; };

int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int n, m; cin >> n >> m;
    vector<Event> ev(m);
    vector<long long> vals;
    vals.push_back(0);
    for (int i = 0; i < m; i++) {
        char t; int x; long long y; cin >> t >> x >> y;
        ev[i] = {t, x, y};
        vals.push_back(y);
    }
    sort(vals.begin(), vals.end());
    vals.erase(unique(vals.begin(), vals.end()), vals.end());
    int S = (int)vals.size();
    vector<long long> bitCnt(S + 1, 0), bitSum(S + 1, 0);
    auto upd = [&](int idx, long long dc, long long ds) {
        for (++idx; idx <= S; idx += idx & -idx) {
            bitCnt[idx] += dc; bitSum[idx] += ds;
        }
    };
    auto pre = [&](int idx, long long &c, long long &s) {
        c = 0; s = 0;
        for (++idx; idx > 0; idx -= idx & -idx) {
            c += bitCnt[idx]; s += bitSum[idx];
        }
    };
    vector<long long> cur(n + 1, 0);
    int zeroIdx = (int)(lower_bound(vals.begin(), vals.end(), 0) - vals.begin());
    upd(zeroIdx, n, 0);
    for (const auto &e : ev) {
        if (e.t == 'U') {
            int oi = (int)(lower_bound(vals.begin(), vals.end(), cur[e.x]) - vals.begin());
            upd(oi, -1, -cur[e.x]);
            cur[e.x] = e.y;
            int ni = (int)(lower_bound(vals.begin(), vals.end(), e.y) - vals.begin());
            upd(ni, 1, e.y);
        } else {
            long long c = e.x, s = e.y;
            int idx = (int)(lower_bound(vals.begin(), vals.end(), s) - vals.begin()) - 1;
            long long pc = 0, ps = 0;
            if (idx >= 0) pre(idx, pc, ps);
            long long total = ps + s * (n - pc);
            cout << (total >= c * s ? "TAK" : "NIE") << "\n";
        }
    }
    return 0;
}
// Time: O((n+m) log m), Memory: O(n+m)
