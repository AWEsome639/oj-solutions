#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int N; ll K;
int P[5005]; ll C[5005];
int main(){
    scanf("%d %lld",&N,&K);
    for(int i=1;i<=N;i++) scanf("%d",&P[i]);
    for(int i=1;i<=N;i++) scanf("%lld",&C[i]);
    vector<char> vis(N+1,0);
    ll ans=LLONG_MIN/4;
    for(int s=1;s<=N;s++){
        if(vis[s]) continue;
        vector<ll> seq;
        int cur=s;
        while(!vis[cur]){ vis[cur]=1; seq.push_back(C[P[cur]]); cur=P[cur]; }
        int L=seq.size();
        vector<ll> pre(2*L+1,0);
        for(int i=0;i<2*L;i++) pre[i+1]=pre[i]+seq[i%L];
        ll tot=pre[L];
        for(int i=0;i<L;i++){
            int maxs = (int)min<ll>(K, (ll)L);
            if(K>L && tot>0) maxs=L;
            for(int len=1; len<=maxs; len++){
                ll v = pre[i+len]-pre[i];
                if(K>len && tot>0){ ll extra=(K-len)/L; v += extra*tot; }
                ans=max(ans,v);
            }
        }
    }
    printf("%lld\n",ans);
    return 0;
}
