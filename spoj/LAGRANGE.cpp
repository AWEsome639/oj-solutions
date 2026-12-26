#include <bits/stdc++.h>
using namespace std;
static long long dp[5][32768];
int main(){
    const int MAXN=32767;
    dp[0][0]=1;
    for(int i=1;i*i<=MAXN;i++){
        int q=i*i;
        for(int k=1;k<=4;k++)
            for(int s=q;s<=MAXN;s++)
                dp[k][s]+=dp[k-1][s-q];
    }
    int n;
    while(scanf("%d",&n)==1 && n!=0){
        long long ans=0;
        for(int k=1;k<=4;k++) ans+=dp[k][n];
        printf("%lld\n",ans);
    }
    return 0;
}
