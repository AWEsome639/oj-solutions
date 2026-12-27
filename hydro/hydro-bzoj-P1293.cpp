#include <bits/stdc++.h>
// Sliding window + heap solution
using namespace std;

typedef long long ll;
typedef pair<int, int> pii; // {position, type}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int N, K;
    cin >> N >> K;

    vector<vector<int>> pos(K); // pos[i]: positions of type i
    for (int i = 0; i < K; ++i) {
        int Ti;
        cin >> Ti;
        pos[i].resize(Ti);
        for (int j = 0; j < Ti; ++j) {
            cin >> pos[i][j];
        }
    }

    // Build a list of all beads: {position, type}
    vector<pii> beads;
    for (int i = 0; i < K; ++i) {
        for (int p : pos[i]) {
            beads.emplace_back(p, i);
        }
    }
    sort(beads.begin(), beads.end());

    vector<int> cnt(K, 0);
    int unique = 0;
    int l = 0;
    int ans = INT_MAX;

    for (int r = 0; r < (int)beads.size(); ++r) {
        int t = beads[r].second;
        if (cnt[t] == 0) ++unique;
        ++cnt[t];

        // Try to shrink from left
        while (unique == K) {
            int cur_len = beads[r].first - beads[l].first;
            if (cur_len < ans) ans = cur_len;
            int lt = beads[l].second;
            --cnt[lt];
            if (cnt[lt] == 0) --unique;
            ++l;
        }
    }

    cout << ans << '\n';
    return 0;
}
