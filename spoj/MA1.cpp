#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int M, N;
    cin >> M >> N;
    vector<long long> p(N);
    for (int i = 0; i < N; ++i) cin >> p[i];

    unordered_map<long long, int> cnt;
    vector<vector<long long>> events(M + 2); // events[K] for K=2..M

    for (long long x : p) {
        long long id0 = (x - 1) / M;
        cnt[id0]++;
        long long r = x % M;
        if (r >= 1) {
            long long q = x / M;
            events[(int)(r + 1)].push_back(q);
        }
    }

    int distinct = (int)cnt.size();
    int best = distinct;
    vector<int> bestK;
    bestK.push_back(1);

    for (int K = 2; K <= M; ++K) {
        for (long long old : events[K]) {
            auto it = cnt.find(old);
            if (it != cnt.end()) {
                it->second--;
                if (it->second == 0) {
                    cnt.erase(it);
                    distinct--;
                }
            }
            long long nw = old - 1;
            auto it2 = cnt.find(nw);
            if (it2 == cnt.end()) {
                cnt[nw] = 1;
                distinct++;
            } else {
                it2->second++;
            }
        }
        if (distinct < best) {
            best = distinct;
            bestK.clear();
            bestK.push_back(K);
        } else if (distinct == best) {
            bestK.push_back(K);
        }
    }

    cout << best << "\n";
    for (size_t i = 0; i < bestK.size(); ++i) {
        if (i) cout << " ";
        cout << bestK[i];
    }
    cout << "\n";

    return 0;
}
