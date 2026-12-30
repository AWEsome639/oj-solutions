#include <cstdio>
#include <cstring>
#include <algorithm>
using namespace std;
int main(){
    int T; if(scanf("%d",&T)!=1) return 0;
    while(T--){
        int n; scanf("%d",&n);
        static char g[2][64];
        scanf("%s",g[0]); scanf("%s",g[1]);
        int W=0; for(int r=0;r<2;r++) for(int c=0;c<n;c++) if(g[r][c]=='.') W++;
        const int INF=1e9;
        // dp[mask] minimal cells used for a valid path ending in column c covering rows in mask
        int dp[4]; for(int m=0;m<4;m++) dp[m]=INF;
        int wt[4]; // cost of mask in this column (only if all cells white)
        for(int c=0;c<n;c++){
            int nd[4]; for(int m=0;m<4;m++) nd[m]=INF;
            int cost[4]={0,0,0,0};
            for(int m=1;m<4;m++){
                bool ok=true;
                if(m&1) ok = ok && g[0][c]=='.';
                if(m&2) ok = ok && g[1][c]=='.';
                if(!ok) continue;
                cost[m] = (m&1?1:0) + (m&2?1:0);
            }
            for(int m=1;m<4;m++){
                if(cost[m]==0 && m!=0) { /* unavailable */ }
            }
            // availability flag
            bool av[4]={false,false,false,false};
            for(int m=1;m<4;m++){
                bool ok=true;
                if(m&1) ok = ok && g[0][c]=='.';
                if(m&2) ok = ok && g[1][c]=='.';
                av[m]=ok;
            }
            if(c==0){
                for(int m=1;m<4;m++) if(av[m]) nd[m]=cost[m];
            } else {
                for(int pm=1;pm<4;pm++){
                    if(dp[pm]>=INF) continue;
                    for(int m=1;m<4;m++){
                        if(!av[m]) continue;
                        // need a common row between pm and m for horizontal adjacency
                        if(!(pm & m)) continue;
                        int v=dp[pm]+cost[m];
                        if(v<nd[m]) nd[m]=v;
                    }
                }
            }
            for(int m=0;m<4;m++) dp[m]=nd[m];
        }
        int best=INF;
        for(int m=1;m<4;m++) best=min(best,dp[m]);
        printf("%d\n", W-best);
    }
    return 0;
}
