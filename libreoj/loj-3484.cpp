#include <bits/stdc++.h>
using namespace std;
const long long MOD = 1000000007;
int main(){
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int n,k; cin>>n>>k;
    map<string,int> cnt;
    for(int i=0;i<n;i++){
        string s; cin>>s;
        sort(s.begin(),s.end());
        cnt[s]++;
    }
    vector<long long> fact(n+1), invfact(n+1);
    auto pw=[&](long long a,long long b){
        long long r=1;
        while(b){ if(b&1)r=r*a%MOD; a=a*a%MOD; b>>=1; }
        return r;
    };
    fact[0]=1;
    for(int i=1;i<=n;i++) fact[i]=fact[i-1]*i%MOD;
    invfact[n]=pw(fact[n],MOD-2);
    for(int i=n;i>=1;i--) invfact[i-1]=invfact[i]*i%MOD;
    auto C=[&](int a,int b)->long long{
        if(b<0||b>a) return 0;
        return fact[a]*invfact[b]%MOD*invfact[a-b]%MOD;
    };
    vector<long long> dp(k+1,0); dp[0]=1;
    for(auto &pr:cnt){
        int s=pr.second;
        vector<long long> ndp(k+1,0);
        for(int j=0;j<=k;j++){
            if(!dp[j]) continue;
            for(int t=0;t<=s;t++){
                int q=t*(t-1)/2;
                if(j+q>k) break;
                ndp[j+q]=(ndp[j+q]+dp[j]*C(s,t))%MOD;
            }
        }
        dp.swap(ndp);
    }
    cout<<dp[k]<<"\n";
    return 0;
}
// Time: O(n*k), Memory: O(k)
