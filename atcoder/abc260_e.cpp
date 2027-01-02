#include <bits/stdc++.h>
using namespace std;
int main(){
    int N, M;
    scanf("%d %d", &N, &M);
    vector<pair<int,int>> pr(N);
    int maxA = 0, minB = INT_MAX;
    for (int i = 0; i < N; i++) {
        scanf("%d %d", &pr[i].first, &pr[i].second);
        maxA = max(maxA, pr[i].first);
        minB = min(minB, pr[i].second);
    }
    sort(pr.begin(), pr.end());
    priority_queue<int> pq; // max B among pairs with A < L
    vector<int> diff(M + 3, 0);
    int ptr = 0;
    int lim = min(M, minB);
    for (int L = 1; L <= lim; L++) {
        while (ptr < N && pr[ptr].first < L) { pq.push(pr[ptr].second); ptr++; }
        int R = 0;
        if (maxA >= L) R = maxA;
        int hi = M - L + 1;
        // pairs already in pq all have B >= L because L <= minB
        if (!pq.empty()) R = max(R, pq.top());
        int need = (R == 0 ? 1 : R - L + 1);
        if (need <= hi) { diff[need]++; diff[hi + 1]--; }
    }
    int cur = 0;
    for (int k = 1; k <= M; k++) {
        cur += diff[k];
        printf("%d%c", cur, k == M ? '\n' : ' ');
    }
    return 0;
}
