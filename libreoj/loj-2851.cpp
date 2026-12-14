#include <bits/stdc++.h>
using namespace std;

int N, D, M;
vector<vector<int>> release;

bool feasible(int K, vector<vector<int>> *plan) {
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
    if (plan) {
        for (int d = 1; d <= N; d++) (*plan)[d].clear();
    }
    for (int d = 1; d <= N; d++) {
        for (int id : release[d]) pq.push({d + D, id});
        while (!pq.empty() && pq.top().first < d) return false;
        for (int k = 0; k < K && !pq.empty(); k++) {
            auto dl = pq.top(); pq.pop();
            if (plan) (*plan)[d].push_back(dl.second);
        }
    }
    return pq.empty();
}

int main() {
    scanf("%d %d %d", &N, &D, &M);
    release.assign(N + 1, {});
    for (int i = 1; i <= M; i++) {
        int s;
        scanf("%d", &s);
        release[s].push_back(i);
    }
    int lo = 0, hi = M, ans = M;
    while (lo <= hi) {
        int mid = (lo + hi) / 2;
        if (feasible(mid, nullptr)) {
            ans = mid;
            hi = mid - 1;
        } else {
            lo = mid + 1;
        }
    }
    vector<vector<int>> plan(N + 1);
    feasible(ans, &plan);
    printf("%d\n", ans);
    for (int d = 1; d <= N; d++) {
        for (int id : plan[d]) printf("%d ", id);
        printf("0\n");
    }
    return 0;
}
// Time: O((M+N) log M log M), Memory: O(M+N)
