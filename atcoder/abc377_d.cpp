#include <bits/stdc++.h>
using namespace std;

int main() {
    int N, M;
    scanf("%d %d", &N, &M);
    
    const int INF = M + 1;
    vector<int> best(M + 2, INF);
    
    for (int i = 0; i < N; i++) {
        int L, R;
        scanf("%d %d", &L, &R);
        if (R < best[L]) best[L] = R;
    }
    
    // minR_for_l[l] = min{R_i : L_i >= l}
    vector<int> minR(M + 2, INF);
    minR[M + 1] = INF;
    for (int l = M; l >= 1; l--) {
        minR[l] = min(best[l], minR[l + 1]);
    }
    
    long long ans = 0;
    for (int l = 1; l <= M; l++) {
        if (minR[l] == INF) {
            ans += (long long)(M - l + 1);
        } else {
            ans += (long long)max(0, minR[l] - l);
        }
    }
    
    printf("%lld\n", ans);
    return 0;
}
