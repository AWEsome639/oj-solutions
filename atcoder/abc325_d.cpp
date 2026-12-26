#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    vector<pair<long long, long long>> jobs(N);
    for (int i = 0; i < N; ++i) {
        long long T, D;
        cin >> T >> D;
        jobs[i] = {T, T + D};
    }
    sort(jobs.begin(), jobs.end());
    priority_queue<long long, vector<long long>, greater<long long>> pq;
    int idx = 0, ans = 0;
    long long cur = 0;
    while (idx < N || !pq.empty()) {
        if (pq.empty()) cur = max(cur, jobs[idx].first);
        while (idx < N && jobs[idx].first <= cur) {
            pq.push(jobs[idx].second);
            ++idx;
        }
        while (!pq.empty() && pq.top() < cur) pq.pop();
        if (!pq.empty()) {
            pq.pop();
            ++ans;
            ++cur;  // one microsecond recharge before the next print
        }
    }
    cout << ans << '\n';
    return 0;
}
