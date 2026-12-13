#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll mod=1000000007;
int k;
int n[50005];
const int inf=1e8;
ll compute_sum(vector<pair<int,int>> li){
    int maxn=0;
    vector<ll> prefix_prod, suffix_prod;
    vector<vector<int>> graphs(k);
    for(auto &p:li) graphs[p.second].push_back(p.first);
    for(int i=0;i<k;i++){
        vector<ll> cnt(2*n[i],0);
        maxn=max(maxn,2*n[i]);
        while((int)prefix_prod.size()<maxn) prefix_prod.push_back(1);
        while((int)suffix_prod.size()<=maxn) suffix_prod.push_back(1);
        for(int x:graphs[i]) cnt[x]++;
        for(int j=0;j<2*n[i];j++){
            if(j>0) cnt[j]+=cnt[j-1];
            prefix_prod[j]=prefix_prod[j]*cnt[j]%mod;
        }
        suffix_prod[2*n[i]]=suffix_prod[2*n[i]]*cnt[2*n[i]-1]%mod;
    }
    for(int i=1;i<(int)suffix_prod.size();i++) suffix_prod[i]=suffix_prod[i]*suffix_prod[i-1]%mod;
    ll ans=0;
    for(int i=1;i<maxn;i++){
        ll cur=(prefix_prod[i]*suffix_prod[i]-prefix_prod[i-1]*suffix_prod[i-1])%mod;
        ans=(ans+cur*(ll)i)%mod;
    }
    if(ans<0) ans+=mod;
    return ans;
}
int main(){
    scanf("%d",&k);
    vector<pair<int,int>> evens, odds, both;
    for(int g=0;g<k;g++){
        int m; scanf("%d%d",&n[g],&m);
        vector<vector<int>> adj(2*n[g]);
        for(int j=0;j<m;j++){
            int a,b; scanf("%d%d",&a,&b); a--; b--;
            adj[a].push_back(n[g]+b);
            adj[b].push_back(n[g]+a);
            adj[n[g]+a].push_back(b);
            adj[n[g]+b].push_back(a);
        }
        vector<int> dist(2*n[g],inf);
        vector<int> li;
        dist[0]=0; li.push_back(0);
        for(int j=0;j<(int)li.size();j++){
            int now=li[j];
            for(int to:adj[now]) if(dist[to]==inf){dist[to]=dist[now]+1;li.push_back(to);}
        }
        for(int j=0;j<n[g];j++){
            if(dist[j]<inf) evens.push_back({dist[j],g});
            if(dist[j+n[g]]<inf) odds.push_back({dist[j+n[g]],g});
            if(max(dist[j],dist[j+n[g]])<inf) both.push_back({max(dist[j],dist[j+n[g]]),g});
        }
    }
    ll ans=(compute_sum(evens)+compute_sum(odds)-compute_sum(both))%mod;
    if(ans<0) ans+=mod;
    printf("%lld\n",ans);
    return 0;
}
// Time: O(sum N + sum M), Memory: O(sum N + K)
