#include <bits/stdc++.h>
// Building Repair Problem
// Greedy + Priority Queue

using namespace std;

typedef long long ll;
typedef pair<int, int> pii;

int main() {
    int n;
    scanf("%d", &n);
    vector<pii> jobs(n);
    for (int i = 0; i < n; ++i) {
        int t1, t2;
        scanf("%d%d", &t1, &t2);
        jobs[i] = {t2, t1}; // sort by deadline
    }
    sort(jobs.begin(), jobs.end());
    // min-heap for deadlines, max-heap for durations
    priority_queue<int> pq;
    ll curr_time = 0;
    for (int i = 0; i < n; ++i) {
        int deadline = jobs[i].first;
        int duration = jobs[i].second;
        curr_time += duration;
        pq.push(duration);
        if (curr_time > deadline) {
            // Remove the job with the largest duration
            curr_time -= pq.top();
            pq.pop();
        }
    }
    printf("%d\n", (int)pq.size());
    return 0;
}
