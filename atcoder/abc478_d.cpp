#include <bits/stdc++.h>
using namespace std;

int main() {
    int N, Q;
    scanf("%d %d", &N, &Q);
    
    vector<vector<pair<int,int>>> byX(Q + 1);
    
    for (int i = 0; i < Q; i++) {
        int L, R, X;
        scanf("%d %d %d", &L, &R, &X);
        byX[X].push_back({L, R});
    }
    
    vector<int> diff(N + 2, 0);
    
    for (int x = 1; x <= Q; x++) {
        if (byX[x].empty()) continue;
        auto& intervals = byX[x];
        sort(intervals.begin(), intervals.end());
        
        int curL = intervals[0].first, curR = intervals[0].second;
        for (size_t j = 1; j < intervals.size(); j++) {
            if (intervals[j].first <= curR + 1) {
                curR = max(curR, intervals[j].second);
            } else {
                diff[curL]++;
                diff[curR + 1]--;
                curL = intervals[j].first;
                curR = intervals[j].second;
            }
        }
        diff[curL]++;
        diff[curR + 1]--;
    }
    
    int cur = 0;
    for (int i = 1; i <= N; i++) {
        cur += diff[i];
        if (i > 1) printf(" ");
        printf("%d", cur);
    }
    printf("\n");
    
    return 0;
}
