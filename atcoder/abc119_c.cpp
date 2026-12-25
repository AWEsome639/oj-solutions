#include <bits/stdc++.h>
using namespace std;

// N: number of bamboos
// A, B, C: target lengths
// l: initial bamboo lengths

int N, A, B, C;
vector<int> l;

// For each bamboo, assign it to A, B, C, or not used (0,1,2,3)
int dfs(int idx, vector<int> v[3]) {
    if (idx == N) {
        // Each of A,B,C must have at least one bamboo
        for (int i = 0; i < 3; ++i) if (v[i].empty()) return 1e9;
        int cost = 0;
        int target[3] = {A, B, C};
        for (int i = 0; i < 3; ++i) {
            int sum = 0;
            for (int x : v[i]) sum += x;
            // For each composition (if more than one bamboo), cost 10 MP per combine
            cost += (v[i].size() - 1) * 10;
            // For extension/shortening
            cost += abs(sum - target[i]);
        }
        return cost;
    }
    int res = 1e9;
    // Try assign l[idx] to A, B, C, or not used
    for (int i = 0; i < 4; ++i) {
        if (i < 3) v[i].push_back(l[idx]);
        res = min(res, dfs(idx + 1, v));
        if (i < 3) v[i].pop_back();
    }
    return res;
}

int main() {
    // Input
    cin >> N >> A >> B >> C;
    l.resize(N);
    for (int i = 0; i < N; ++i) cin >> l[i];
    vector<int> v[3];
    int ans = dfs(0, v);
    cout << ans << endl;
    return 0;
}
