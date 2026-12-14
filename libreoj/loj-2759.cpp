#include <bits/stdc++.h>
using namespace std;

bool chmin(long long &a,long long b){ if(a>b){a=b;return true;} return false; }

int main(){
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int N,M; long long X;
    cin>>N>>M>>X;
    vector<long long> H(N+1);
    for(int i=1;i<=N;i++) cin>>H[i];
    vector<vector<pair<int,long long>>> G(N+1);
    for(int i=0;i<M;i++){
        int a,b; long long w; cin>>a>>b>>w;
        G[a].push_back({b,w}); G[b].push_back({a,w});
    }
    const long long INF=1LL<<50;
    auto height=[&](int v,long long dis)->long long{
        long long res=max(0LL,X-dis);
        return min(res,H[v]);
    };
    auto dist=[&](int from,int to,long long h,long long w)->long long{
        if(h-w>=H[to]) return h-H[to];
        if(h-w>=0) return w;
        if(H[from]-w>=0) return 2*w-h;
        return INF;
    };
    vector<long long> dp(N+1,INF);
    dp[1]=0;
    priority_queue<pair<long long,int>, vector<pair<long long,int>>, greater<pair<long long,int>>> pq;
    pq.push({0,1});
    while(!pq.empty()){
        auto cur=pq.top(); pq.pop();
        int v=cur.second; long long dis=cur.first;
        if(dis>dp[v]) continue;
        long long h=height(v,dp[v]);
        for(auto &e:G[v]){
            int nv=e.first; long long w=e.second;
            long long nd=dp[v]+dist(v,nv,h,w);
            if(chmin(dp[nv],nd)) pq.push({dp[nv],nv});
        }
    }
    if(dp[N]>=INF){ cout<<-1<<"\n"; return 0; }
    long long h=height(N,dp[N]);
    long long ans=dp[N]+(H[N]-h);
    cout<<ans<<"\n";
    return 0;
}
// Time: O(M log N), Memory: O(N+M)
