#include <bits/stdc++.h>
using namespace std;
// ABC116 D: take top K by deliciousness, then repeatedly trade the smallest
// "redundant" piece (a kind that keeps at least one other chosen piece) for the
// best piece of an unused kind, while the trade gains deliciousness.
int main() {
    int N, K;
    if (scanf("%d %d", &N, &K) != 2) return 0;
    vector<pair<long long, int>> p(N);
    for (int i = 0; i < N; i++) {
        int t; long long d;
        scanf("%d %lld", &t, &d);
        p[i] = {d, t};
    }
    sort(p.begin(), p.end(), [](const pair<long long,int>& a, const pair<long long,int>& b) {
        if (a.first != b.first) return a.first > b.first;
        return a.second < b.second;
    });
    vector<multiset<long long>> sel(N + 2);
    multiset<pair<long long,int>> dups; // pieces whose kind keeps >= 2 chosen pieces
    long long sum = 0;
    long long kinds = 0;
    for (int i = 0; i < K; i++) {
        long long d = p[i].first; int t = p[i].second;
        sel[t].insert(d);
        sum += d;
        if (sel[t].size() == 1) kinds++;
        else if (sel[t].size() == 2) { for (long long v : sel[t]) dups.insert({v, t}); }
        else dups.insert({d, t});
    }
    long long ans = sum + kinds * kinds;
    // kinds not chosen yet, best piece first
    priority_queue<pair<long long,int>> pq; // (deliciousness, kind)
    vector<int> chosen(N + 2, 0);
    for (int i = 0; i < K; i++) chosen[p[i].second] = 1;
    vector<long long> best(N + 2, -1);
    for (int i = 0; i < N; i++) if (best[p[i].second] < 0) best[p[i].second] = p[i].first;
    for (int t = 1; t <= N; t++) if (best[t] >= 0 && !chosen[t]) pq.push({best[t], t});
    while (!pq.empty() && !dups.empty()) {  // keep trading even at a loss: the kinds^2 bonus may pay it back
        long long r = pq.top().first; int nt = pq.top().second;
        auto it = dups.begin();
        long long drem = it->first; int kt = it->second;
        // remove piece (drem, kt)
        dups.erase(it);
        auto sit = sel[kt].find(drem);
        sel[kt].erase(sit);
        if (sel[kt].size() == 1) {
            long long only = *sel[kt].begin();
            auto dit = dups.find({only, kt});
            if (dit != dups.end()) dups.erase(dit);
        }
        sum -= drem;
        // add piece (r, nt); nt has no chosen piece yet
        pq.pop();
        sel[nt].insert(r);
        sum += r;
        kinds++;
        ans = max(ans, sum + kinds * kinds);
    }
    printf("%lld\n", ans);
    return 0;
}
