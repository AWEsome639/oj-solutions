#include <cstdio>
#include <vector>
#include <algorithm>
typedef long long ll;
int main(){
    int N, X, Y;
    if(scanf("%d %d %d",&N,&X,&Y)!=3) return 0;
    std::vector<int> A(N), B(N);
    for(int i=0;i<N;i++) scanf("%d %d",&A[i],&B[i]);
    const int INF = 1000000007;
    std::vector<std::vector<int> > dp(N+1, std::vector<int>(X+1, INF));
    dp[0][0]=0;
    for(int it=0; it<N; it++){
        for(int c=N-1;c>=0;c--){
            for(int s=X; s>=0; s--){
                if(dp[c][s]==INF) continue;
                int ns = s + A[it];
                if(ns > X) continue;
                int nv = dp[c][s] + B[it];
                if(nv < dp[c+1][ns]) dp[c+1][ns] = nv;
            }
        }
    }
    int bestk=-1;
    for(int c=0;c<=N;c++){
        bool ok=false;
        for(int s=0;s<=X;s++) if(dp[c][s] <= Y){ ok=true; break; }
        if(ok) bestk=c;
    }
    int ans = bestk+1;
    if(ans > N) ans = N;
    printf("%d\n", ans);
    return 0;
}
