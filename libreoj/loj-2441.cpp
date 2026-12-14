#include <bits/stdc++.h>
using namespace std;

int n, Q;
vector<int> parent_, sz_;
vector<long long> w, tag, mx;
vector<vector<int>> members;
vector<multiset<long long>> wset;
multiset<long long> globalMx;
long long gadd = 0;

int find(int x) {
    while (parent_[x] != x) { parent_[x] = parent_[parent_[x]]; x = parent_[x]; }
    return x;
}

int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    cin >> n;
    parent_.resize(n + 1); sz_.resize(n + 1, 1);
    w.resize(n + 1); tag.resize(n + 1, 0); mx.resize(n + 1);
    members.resize(n + 1); wset.resize(n + 1);
    for (int i = 1; i <= n; i++) {
        cin >> w[i];
        parent_[i] = i;
        members[i].push_back(i);
        wset[i].insert(w[i]);
        mx[i] = w[i];
        globalMx.insert(w[i]);
    }
    cin >> Q;
    while (Q--) {
        string op; cin >> op;
        if (op == "U") {
            int x, y; cin >> x >> y;
            int rx = find(x), ry = find(y);
            if (rx == ry) continue;
            if (sz_[rx] < sz_[ry]) swap(rx, ry);
            globalMx.erase(globalMx.find(mx[rx]));
            globalMx.erase(globalMx.find(mx[ry]));
            for (int y2 : members[ry]) {
                w[y2] += tag[ry] - tag[rx];
                wset[rx].insert(w[y2]);
                parent_[y2] = rx;
                members[rx].push_back(y2);
            }
            sz_[rx] += sz_[ry];
            members[ry].clear(); wset[ry].clear();
            mx[rx] = tag[rx] + *wset[rx].rbegin();
            globalMx.insert(mx[rx]);
        } else if (op == "A1") {
            int x; long long v; cin >> x >> v;
            int r = find(x);
            wset[r].erase(wset[r].find(w[x]));
            w[x] += v;
            wset[r].insert(w[x]);
            long long nm = tag[r] + *wset[r].rbegin();
            if (nm != mx[r]) {
                globalMx.erase(globalMx.find(mx[r]));
                mx[r] = nm;
                globalMx.insert(mx[r]);
            }
        } else if (op == "A2") {
            int x; long long v; cin >> x >> v;
            int r = find(x);
            globalMx.erase(globalMx.find(mx[r]));
            tag[r] += v; mx[r] += v;
            globalMx.insert(mx[r]);
        } else if (op == "A3") {
            long long v; cin >> v;
            gadd += v;
        } else if (op == "F1") {
            int x; cin >> x;
            int r = find(x);
            cout << w[x] + tag[r] + gadd << "\n";
        } else if (op == "F2") {
            int x; cin >> x;
            int r = find(x);
            cout << mx[r] + gadd << "\n";
        } else {
            cout << *globalMx.rbegin() + gadd << "\n";
        }
    }
    return 0;
}
// Time: O((N+Q) log^2 N), Memory: O(N+Q)
