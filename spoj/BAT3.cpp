#include <bits/stdc++.h>
using namespace std;
static int a[1005], dp[1005];
int main(){
    int T;
    if(scanf("%d",&T)!=1) return 0;
    while(T--){
        int n,m;
        scanf("%d %d",&n,&m);
        for(int i=0;i<n;i++) scanf("%d",&a[i]);
        for(int i=0;i<n;i++) dp[i]=1;
        for(int i=n-2;i>=0;i--){
            for(int j=i+1;j<n;j++){
                if(a[j]<a[i] || i==m){
                    if(1+dp[j]>dp[i]) dp[i]=1+dp[j];
                }
            }
        }
        int ans=0;
        for(int i=0;i<n;i++) ans=max(ans,dp[i]);
        printf("%d\n",ans);
    }
    return 0;
}
