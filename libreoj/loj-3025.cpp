#include <bits/stdc++.h>
using namespace std;
struct FloorQ { vector<int> ids; int head; FloorQ():head(0){} };
int main() {
    int n;
    long long m;
    scanf("%d %lld", &n, &m);
    vector<long long> t(n), a(n);
    for (int i = 0; i < n; i++) scanf("%lld %lld", &t[i], &a[i]);
    vector<char> answered(n, 0);
    vector<long long> ans(n, 0);
    priority_queue<pair<long long,int>, vector<pair<long long,int>>, greater<pair<long long,int>>> pq;
    map<long long, FloorQ> floors;
    int j = 0;
    long long now = 0;
    int done = 0;
    auto addUpTo = [&](long long limit) {
        while (j < n && t[j] <= limit) {
            pq.push(make_pair(t[j], j));
            floors[a[j]].ids.push_back(j);
            j++;
        }
    };
    auto board = [&](long long f, long long arr, long long pass) {
        auto it = floors.find(f);
        if (it == floors.end()) return;
        FloorQ &q = it->second;
        while (q.head < (int)q.ids.size() && t[q.ids[q.head]] <= pass) {
            int id = q.ids[q.head++];
            if (!answered[id]) { answered[id] = 1; ans[id] = arr; done++; }
        }
        if (q.head == (int)q.ids.size()) floors.erase(it);
    };
    while (done < n) {
        addUpTo(now);
        if (pq.empty()) { now = t[j]; continue; }
        pair<long long,int> top = pq.top(); pq.pop();
        int id = top.second;
        if (answered[id]) continue;
        long long h = a[id];
        long long start = max(now, t[id]);
        long long topTime = start + (h - 1);
        addUpTo(topTime);
        long long final = topTime + (h - 1);
        board(h, final, topTime);
        addUpTo(final);
        vector<long long> cand;
        for (auto &kv : floors) if (kv.first < h) cand.push_back(kv.first);
        sort(cand.rbegin(), cand.rend());
        for (long long f : cand) {
            long long pass = topTime + (h - f);
            board(f, final, pass);
        }
        now = final;
    }
    for (int i = 0; i < n; i++) printf("%lld\n", ans[i]);
    return 0;
}
// Time: O(n log n), Memory: O(n)
