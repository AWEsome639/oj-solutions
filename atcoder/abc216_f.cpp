#include <bits/stdc++.h>
using namespace std;
const long long MOD=998244353;
const int MAXS=5000;
int main(){
    int n; scanf("%d",&n);
    vector<int> A(n),B(n);
    for(int i=0;i<n;i++) scanf("%d",&A[i]);
    for(int i=0;i<n;i++) scanf("%d",&B[i]);
    vector<int> ord(n); for(int i=0;i<n;i++) ord[i]=i;
    sort(ord.begin(),ord.end(),[&A](int x,int y){ return A[x]<A[y]; });
    vector<long long> dp(MAXS+1,0); dp[0]=1;
    long long ans=0;
    for(int k=0;k<n;k++){
        int i=ord[k];
        int lim=A[i]-B[i];
        for(int s=0;s<=lim && s<=MAXS;s++) ans=(ans+dp[s])%MOD;
        for(int s=MAXS;s>=0;s--){
            if(dp[s] && s+B[i]<=MAXS) dp[s+B[i]]=(dp[s+B[i]]+dp[s])%MOD;
        }
    }
    printf("%lld\n",ans%MOD);
    return 0;
}
