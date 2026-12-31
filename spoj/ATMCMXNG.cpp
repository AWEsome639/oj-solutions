#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){
    int n;
    if(scanf("%d",&n)!=1) return 0;
    vector<int> a(n);
    for(int i=0;i<n;i++) if(scanf("%d",&a[i])!=1) return 0;
    if(n==1){ printf("0\n"); return 0; }
    vector<int> s(n+1,0);
    for(int i=0;i<n;i++) s[i+1]=(s[i]+a[i])%100;
    const ll INF=LLONG_MAX/4;
    vector<vector<ll>> dp(n,vector<ll>(n,INF));
    for(int i=0;i<n;i++) dp[i][i]=0;
    for(int len=2;len<=n;len++)
      for(int i=0;i+len-1<n;i++){
        int j=i+len-1;
        for(int k=i;k<j;k++){
            ll lv=(s[k+1]-s[i]+100)%100;
            ll rv=(s[j+1]-s[k+1]+100)%100;
            ll v=dp[i][k]+dp[k+1][j]+lv*rv;
            if(v<dp[i][j]) dp[i][j]=v;
        }
      }
    printf("%lld\n",dp[0][n-1]);
    return 0;
}
