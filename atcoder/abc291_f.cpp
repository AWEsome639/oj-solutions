#include <bits/stdc++.h>
using namespace std;
int main(){
    int N, M; if (scanf("%d %d", &N, &M) != 2) return 0;
    vector<string> S(N);
    for (int i = 0; i < N; i++){ char buf[32]; if (scanf("%31s", buf) != 1) return 0; S[i] = string(buf); }
    const int INF = 1000000000;
    vector<int> ds(N, INF), dt(N, INF);
    ds[0] = 0;
    for (int i = 0; i < N; i++){
        if (ds[i] == INF) continue;
        for (int d = 1; d <= M; d++){
            if (S[i][d-1] != '1') continue;
            int j = i + d; if (j >= N) break;
            if (ds[j] > ds[i] + 1) ds[j] = ds[i] + 1;
        }
    }
    dt[N-1] = 0;
    for (int i = N - 2; i >= 0; i--){
        for (int d = 1; d <= M; d++){
            if (S[i][d-1] != '1') continue;
            int j = i + d; if (j >= N) break;
            if (dt[j] != INF && dt[i] > dt[j] + 1) dt[i] = dt[j] + 1;
        }
    }
    vector<int> ans(N, -1);
    for (int k = 1; k <= N - 2; k++){
        int best = INF;
        int lo = max(0, k - M);
        for (int i = lo; i < k; i++){
            if (ds[i] == INF) continue;
            for (int d = 1; d <= M; d++){
                if (S[i][d-1] != '1') continue;
                int j = i + d; if (j >= N) break;
                if (j <= k) continue;
                if (dt[j] == INF) continue;
                int c = ds[i] + 1 + dt[j];
                if (c < best) best = c;
            }
        }
        ans[k] = (best == INF ? -1 : best);
    }
    for (int k = 1; k <= N - 2; k++){ if (k > 1) printf(" "); printf("%d", ans[k]); }
    printf("\n");
    return 0;
}
