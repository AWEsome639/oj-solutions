#include <bits/stdc++.h>
using namespace std;
int main(){
    int N; if(scanf("%d",&N)!=1) return 0;
    vector<string> S(N);
    for(int i=0;i<N;i++){ char buf[200]; scanf("%s",buf); S[i]=buf; }
    const int INF=1e9;
    int M=N+1; // c values 0..N (0 = no operation)
    vector<int> dp(M, INF);
    for(int c0=0;c0<=N;c0++) dp[c0] = (c0>0)?1:0;
    for(int i=0;i<N;i++){
        vector<int> nd(M, INF);
        vector<int> dots;
        for(int j=0;j<N;j++) if(S[i][j]=='.') dots.push_back(j+1);
        for(int ci=0;ci<=N;ci++){
            for(int cp=0;cp<=N;cp++){
                if(dp[cp]>=INF) continue;
                bool ok=true;
                for(int j: dots){
                    if(j<=ci) continue;
                    if(cp>0 && j>=cp) continue;
                    ok=false; break;
                }
                if(!ok) continue;
                int add=(ci>0)?1:0;
                nd[ci]=min(nd[ci], dp[cp]+add);
            }
        }
        dp=nd;
    }
    int ans=INF; for(int c=0;c<=N;c++) ans=min(ans,dp[c]);
    printf("%d\n",ans);
    return 0;
}
