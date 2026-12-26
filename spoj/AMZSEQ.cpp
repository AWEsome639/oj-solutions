#include <bits/stdc++.h>
using namespace std;
int main(){
    int N;
    if(scanf("%d",&N)!=1) return 0;
    if(N<=0){ printf("%d\n", N==0?1:0); return 0; }
    long long dp[3]={1,1,1};
    for(int i=2;i<=N;i++){
        long long nd[3]={0,0,0};
        for(int a=0;a<3;a++)
            for(int b=0;b<3;b++)
                if(abs(a-b)<=1) nd[b]+=dp[a];
        for(int d=0;d<3;d++) dp[d]=nd[d];
    }
    printf("%lld\n", dp[0]+dp[1]+dp[2]);
    return 0;
}
