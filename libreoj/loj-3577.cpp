#include <bits/stdc++.h>
using namespace std;

struct Fenwick{
    int n; vector<int> t;
    Fenwick(int n):n(n),t(n+1,0){}
    void add(int i,int v){ for(;i<=n;i+=i&-i) t[i]+=v; }
    int sum(int i){ int s=0; for(;i>0;i-=i&-i) s+=t[i]; return s; }
};

int main(){
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int N,K,Q; cin>>N>>K>>Q;
    vector<int> A(N+1);
    for(int i=1;i<=N;i++) cin>>A[i];
    vector<int> qj(Q+1);
    vector<int> P(K+1);
    for(int i=1;i<=K;i++) P[i]=i;
    for(int t=1;t<=Q;t++){
        cin>>qj[t];
        int j=qj[t];
        swap(P[j],P[j+1]);
    }
    unordered_map<long long,int> id;
    id.reserve(Q*2);
    vector<pair<int,int>> pr;
    vector<vector<pair<int,int>>> adj(K+1);
    auto addPair=[&](int x,int y){
        int a=min(x,y), b=max(x,y);
        long long key=1LL*a*(K+1)+b;
        auto it=id.find(key);
        if(it==id.end()){
            int pid=pr.size();
            id[key]=pid;
            pr.push_back({a,b});
            adj[a].push_back({b,pid});
            adj[b].push_back({a,pid});
        }
    };
    // collect pairs from original query sequence (P was reset after first pass)
    for(int i=1;i<=K;i++) P[i]=i;
    for(int t=1;t<=Q;t++){
        int j=qj[t];
        addPair(P[j],P[j+1]);
        swap(P[j],P[j+1]);
    }
    int M=pr.size();
    vector<long long> w(M,0), cnt(K+1,0);
    for(int i=1;i<=N;i++) cnt[A[i]]++;

    vector<int> seen(K+1,0);
    for(int i=1;i<=N;i++){
        int cur=A[i];
        for(auto &e:adj[cur]) if(e.first<cur) w[e.second]+=seen[e.first];
        seen[cur]++;
    }
    auto before=[&](int x,int y)->long long{
        int a=min(x,y), b=max(x,y);
        long long key=1LL*a*(K+1)+b;
        int pid=id[key];
        long long wxy=w[pid];
        if(x==a) return wxy;
        return cnt[x]*cnt[y]-wxy;
    };

    Fenwick fw(K);
    long long ans=0;
    for(int i=1;i<=N;i++){
        ans+= (i-1-fw.sum(A[i]));
        fw.add(A[i],1);
    }
    for(int i=1;i<=K;i++) P[i]=i;
    for(int t=1;t<=Q;t++){
        int j=qj[t];
        int x=P[j], y=P[j+1];
        ans+= before(x,y)-before(y,x);
        swap(P[j],P[j+1]);
        cout<<ans<<"\n";
    }
    return 0;
}
// Time: O(N log K + N*deg + Q), Memory: O(K+Q)
