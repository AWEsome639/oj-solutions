#include <bits/stdc++.h>
using namespace std;
static const long long MOD = 1000000009LL;
int main(){
    int n, k;
    if(!(cin>>n>>k)) return 0;
    vector<char> desc(n+2, 0);
    for(int i=0;i<k;i++){ int p; cin>>p; if(p>=2 && p<=n) desc[p]=1; }
    if(n<=0){ cout<<0<<"\n"; return 0; }
    if(n==1){ cout<<1%MOD<<"\n"; return 0; }
    // dp[j] = number of arrangements of the first i elements where the last one
    // is the j-th smallest among them (1-indexed), matching the pattern so far.
    vector<long long> dp(n+2,0), nd(n+2,0);
    dp[1]=1;
    for(int i=1;i<n;i++){
        // build next layer for i+1 elements
        int m=i+1;
        if(!desc[i+1]){
            // a[i] < a[i+1]: previous rank j must be < j'
            long long run=0; nd[1]=0;
            for(int jp=2;jp<=m;jp++){ run+=dp[jp-1]; if(run>=MOD) run-=MOD; nd[jp]=run; }
            nd[1]=0;
        } else {
            // a[i] > a[i+1]: previous rank j must be >= j'
            long long run=0;
            for(int jp=i;jp>=1;jp--){ run+=dp[jp]; if(run>=MOD) run-=MOD; nd[jp]=run; }
            for(int jp=i+1;jp<=m;jp++) nd[jp]=0;
        }
        for(int t=0;t<=m+1;t++) dp[t]=nd[t];
    }
    long long ans=0;
    for(int j=1;j<=n;j++){ ans+=dp[j]; if(ans>=MOD) ans-=MOD; }
    cout<<ans%MOD<<"\n";
    return 0;
}
