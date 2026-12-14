#include <bits/stdc++.h>
using namespace std;
const int MOD=998244353;
long long gcd(long long a,long long b){ while(b){ long long t=a%b; a=b; b=t; } return a; }
int main(){
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int n; long long k; cin>>n>>k;
    vector<vector<int>> a(n, vector<int>(n));
    for(int i=0;i<n;i++) for(int j=0;j<n;j++) cin>>a[i][j];
    vector<long long> divs;
    map<long long,int> mp;
    for(long long d=1;d*d<=k;d++){
        if(k%d==0){
            divs.push_back(d);
            if(d*d!=k) divs.push_back(k/d);
        }
    }
    sort(divs.begin(),divs.end());
    for(int i=0;i<(int)divs.size();i++) mp[divs[i]]=i;
    int d=divs.size();
    auto gid=[&](long long g){ return mp[g]; };
    vector<vector<vector<int>>> dp(n, vector<vector<int>>(n, vector<int>(d,0)));
    for(int i=0;i<n;i++){
        for(int j=0;j<n;j++){
            if(a[i][j]==-1){ continue; }
            vector<int> acc(d,0);
            if(i==0&&j==0) acc[gid(1)]=1;
            else{
                if(i>0) for(int s=0;s<d;s++) acc[s]=(acc[s]+dp[i-1][j][s])%MOD;
                if(j>0) for(int s=0;s<d;s++) acc[s]=(acc[s]+dp[i][j-1][s])%MOD;
            }
            for(int s=0;s<d;s++){
                if(!acc[s]) continue;
                long long ng=gcd(divs[s]*a[i][j], k);
                int t=gid(ng);
                dp[i][j][t]=(dp[i][j][t]+acc[s])%MOD;
            }
        }
    }
    long long ans=0;
    int target = mp.count(k)?mp[k]:-1;
    if(target==-1){ cout<<0<<"\n"; return 0; }
    for(int s=0;s<d;s++) if(divs[s]==k) ans=(ans+dp[n-1][n-1][s])%MOD;
    cout<<ans<<"\n";
    return 0;
}
// Time: O(n^2 * d * log k), Memory: O(n^2 * d)
