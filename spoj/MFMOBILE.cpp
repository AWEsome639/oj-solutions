#include <bits/stdc++.h>
// ASCII-only comments

using namespace std;

// Hash parameters
const uint64_t MOD1 = 1000000007ULL;
const uint64_t MOD2 = 1000000009ULL;
const uint64_t BASE1 = 911ULL;
const uint64_t BASE2 = 3571ULL;

// Pair hash for double hashing
struct HashPair {
    uint64_t h1, h2;
    bool operator==(const HashPair& o) const {
        return h1 == o.h1 && h2 == o.h2;
    }
};

// Hash combine for two children (unordered)
HashPair combine(const HashPair& a, const HashPair& b) {
    // Order-independent: sort the pairs
    if (a.h1 > b.h1 || (a.h1 == b.h1 && a.h2 > b.h2)) {
        return combine(b, a);
    }
    uint64_t nh1 = (a.h1 * BASE1 + b.h1) % MOD1;
    nh1 = (nh1 * BASE1 + 233) % MOD1;
    uint64_t nh2 = (a.h2 * BASE2 + b.h2) % MOD2;
    nh2 = (nh2 * BASE2 + 233) % MOD2;
    return {nh1, nh2};
}

// Hash for leaf (object id)
HashPair leaf_hash(int id) {
    // id is negative, make it positive and unique
    uint64_t h1 = (uint64_t)(-id + 1000000) * 97 % MOD1;
    uint64_t h2 = (uint64_t)(-id + 1000000) * 89 % MOD2;
    return {h1, h2};
}

// Compute hash for a mobile
HashPair compute_mobile_hash(int n, const vector<pair<int,int>>& bars) {
    // bars[0] is bar 1, bars[i] = {left, right}
    vector<HashPair> hash(n+1); // 1-based
    vector<int> deg(n+1, 0); // number of children to process
    vector<vector<int>> children(n+1); // for each bar, its child bars (indices)
    for (int i = 1; i <= n; ++i) {
        int l = bars[i-1].first, r = bars[i-1].second;
        if (l > 0) { children[i].push_back(l); deg[l]++; }
        if (r > 0) { children[i].push_back(r); deg[r]++; }
    }
    // Postorder iterative: stack of (node, state)
    // state 0: first visit, state 1: children processed
    stack<pair<int,int>> stk;
    vector<int> visited(n+1, 0);
    stk.push({1, 0});
    while (!stk.empty()) {
        int u = stk.top().first, state = stk.top().second;
        stk.pop();
        if (state == 0) {
            stk.push({u, 1});
            int l = bars[u-1].first, r = bars[u-1].second;
            if (l > 0) stk.push({l, 0});
            if (r > 0) stk.push({r, 0});
        } else {
            int l = bars[u-1].first, r = bars[u-1].second;
            HashPair hl, hr;
            if (l > 0) hl = hash[l];
            else hl = leaf_hash(l);
            if (r > 0) hr = hash[r];
            else hr = leaf_hash(r);
            hash[u] = combine(hl, hr);
        }
    }
    return hash[1];
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    vector<pair<int,int>> bars1, bars2;
    int n1, n2;
    cin >> n1;
    bars1.resize(n1);
    for (int i = 0; i < n1; ++i) {
        int a, b; cin >> a >> b;
        bars1[i] = {a, b};
    }
    cin >> n2;
    bars2.resize(n2);
    for (int i = 0; i < n2; ++i) {
        int a, b; cin >> a >> b;
        bars2[i] = {a, b};
    }
    HashPair h1 = compute_mobile_hash(n1, bars1);
    HashPair h2 = compute_mobile_hash(n2, bars2);
    if (h1 == h2) {
        cout << "Fred and Mary might have the same mobile." << endl;
    } else {
        cout << "Fred and Mary have different mobiles." << endl;
    }
    return 0;
}
