#include <bits/stdc++.h>
using namespace std;
static int dp[605][605];
static bool want[605][605];
int main(){
    int T;
    if(scanf("%d",&T)!=1) return 0;
    while(T--){
        int W,H,N;
        scanf("%d %d",&W,&H);
        scanf("%d",&N);
        memset(want,0,sizeof(want));
        for(int i=0;i<N;i++){
            int w,h; scanf("%d %d",&w,&h);
            want[w][h]=true;
        }
        for(int w=1;w<=W;w++){
            for(int h=1;h<=H;h++){
                if(want[w][h]){ dp[w][h]=w*h; continue; }
                int best=0;
                for(int k=1;k*2<=w;k++){
                    int v=dp[k][h]+dp[w-k][h];
                    if(v>best) best=v;
                }
                for(int k=1;k*2<=h;k++){
                    int v=dp[w][k]+dp[w][h-k];
                    if(v>best) best=v;
                }
                dp[w][h]=best;
            }
        }
        printf("%d\n", W*H - dp[W][H]);
    }
    return 0;
}
