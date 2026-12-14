#include <bits/stdc++.h>
using namespace std;
const long long MOD=1000000007;
const long long INV2=500000004;
const long long INVINV2=2; // 1/INV2 mod MOD

long long pw(long long a,long long b){long long r=1;while(b){if(b&1)r=r*a%MOD;a=a*a%MOD;b>>=1;}return r;}

int main(){
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int n; long long k; cin>>n>>k;
    vector<long long> dp(1,1);
    for(int i=2;i<=n;i++){
        int v=(int)(((k-1)%i+i)%i);
        int r=(int)(k%i);
        vector<long long> c(i,0);
        for(int j=0;j<i;j++){
            if(j==v){c[j]=0;continue;}
            int idx=((j-v-1)%(i-1)+(i-1))%(i-1);
            c[j]=INV2*dp[idx]%MOD;
        }
        vector<long long> g(i,0);
        vector<char> vis(i,0);
        for(int s=0;s<i;s++){
            if(vis[s]) continue;
            vector<int> cyc;
            int x=s;
            while(!vis[x]){vis[x]=1;cyc.push_back(x);x=((x-r)%i+i)%i;}
            int L=cyc.size();
            vector<long long> cc(L);
            for(int t=0;t<L;t++) cc[t]=c[cyc[t]];
            long long alL=pw(INV2,L);
            long long invden=pw((1-alL+MOD)%MOD,MOD-2);
            long long alLm1=pw(INV2,L-1);
            long long S=0, powal=1;
            for(int u=0;u<L;u++){S=(S+powal*cc[u])%MOD;powal=powal*INV2%MOD;}
            for(int t=0;t<L;t++){
                g[cyc[t]]=S*invden%MOD;
                long long nS=(S-cc[t]+MOD)%MOD*INVINV2%MOD;
                nS=(nS+alLm1*cc[(t+1)%L])%MOD;
                S=nS;
            }
        }
        dp.swap(g);
    }
    cout<<dp[0]<<"\n";
    return 0;
}
// Time: O(n^2 log n), Memory: O(n)
