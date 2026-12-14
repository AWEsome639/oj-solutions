#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, K;
    long long T;
    cin >> N >> K >> T;
    vector<pair<long long,int>> ev;
    for (int i = 0; i < N; ++i) {
        int m;
        cin >> m;
        for (int j = 0; j < m; ++j) {
            long long t;
            cin >> t;
            ev.push_back({t, i});
        }
    }
    sort(ev.begin(), ev.end());
    int M = (int)ev.size();
    if (M == 0) { cout << T << '\n'; return 0; }

    int cap = N - K;
    unordered_map<int,int> cnt;
    cnt.reserve(N * 2);
    int distinct = 0;
    int left = 0;
    long long ans = ev[0].first;            // prefix gap (0, first event)
    ans = max(ans, T - ev[M-1].first);      // suffix gap (last event, T)

    for (int right = 0; right < M; ++right) {
        int id = ev[right].second;
        if (cnt[id]++ == 0) ++distinct;
        while (distinct > cap) {
            int lid = ev[left].second;
            if (--cnt[lid] == 0) --distinct;
            ++left;
        }
        long long L = (left == 0) ? 0 : ev[left-1].first;
        long long R = (right == M-1) ? T : ev[right+1].first;
        ans = max(ans, R - L);
    }
    cout << ans << '\n';
    return 0;
}
// Time: O(M log M), Memory: O(M)
