#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    while (cin >> N && N) {
        vector<string> words(N);
        for (int i = 0; i < N; ++i) cin >> words[i];
        unordered_map<string, long long> dist;
        priority_queue<pair<long long, string>, vector<pair<long long, string>>, greater<pair<long long, string>>> pq;
        long long ans = LLONG_MAX;
        // initial residuals from ordered pairs of distinct codewords
        for (int i = 0; i < N; ++i) {
            for (int j = 0; j < N; ++j) {
                if (i == j) continue;
                const string &u = words[i], &v = words[j];
                if (v.size() > u.size() && v.compare(0, u.size(), u) == 0) {
                    string r = v.substr(u.size());
                    long long L = (long long)v.size();
                    if (dist.find(r) == dist.end() || dist[r] > L) {
                        dist[r] = L;
                        pq.push({L, r});
                    }
                }
            }
        }
        while (!pq.empty()) {
            auto top = pq.top(); pq.pop();
            long long L = top.first;
            string r = top.second;
            if (dist[r] != L) continue; // stale
            for (const string &c : words) {
                if (c == r) {
                    ans = min(ans, L);
                } else if (r.size() > c.size() && r.compare(0, c.size(), c) == 0) {
                    string nr = r.substr(c.size());
                    if (dist.find(nr) == dist.end() || dist[nr] > L) {
                        dist[nr] = L;
                        pq.push({L, nr});
                    }
                } else if (c.size() > r.size() && c.compare(0, r.size(), r) == 0) {
                    string nr = c.substr(r.size());
                    long long nL = L + (long long)nr.size();
                    if (dist.find(nr) == dist.end() || dist[nr] > nL) {
                        dist[nr] = nL;
                        pq.push({nL, nr});
                    }
                }
            }
        }
        if (ans == LLONG_MAX) cout << -1 << "\n";
        else cout << ans << "\n";
    }
    return 0;
}
