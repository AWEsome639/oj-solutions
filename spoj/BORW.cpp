#include <bits/stdc++.h>
using namespace std;
static int dp[205][205];
static int X[205];
int main(){
    int N;
    while(scanf("%d",&N)==1 && N!=-1){
        for(int i=1;i<=N;i++) scanf("%d",&X[i]);
        for(int i=0;i<=N;i++) for(int j=0;j<=N;j++) dp[i][j]=-1;
        dp[0][0]=0;
        int best=0;
        for(int k=0;k<=N;k++){
            for(int t=0;t<=k;t++){
                for(int rep=0;rep<2;rep++){
                    int i,j;
                    if(rep==0){ i=k; j=t; }
                    else { if(t==k) continue; i=t; j=k; }
                    int cur=dp[i][j];
                    if(cur<0) continue;
                    if(cur>best) best=cur;
                    for(int nx=k+1;nx<=N;nx++){
                        if(i==0 || X[nx]>X[i]){
                            if(cur+1>dp[nx][j]) dp[nx][j]=cur+1;
                        }
                        if(j==0 || X[nx]<X[j]){
                            if(cur+1>dp[i][nx]) dp[i][nx]=cur+1;
                        }
                    }
                }
            }
        }
        printf("%d\n", N-best);
    }
    return 0;
}
