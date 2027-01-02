#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int N;
    if(!(cin>>N)) return 0;
    vector<int> X(N+1); vector<ll> C(N+1);
    for(int i=1;i<=N;i++) cin>>X[i];
    for(int i=1;i<=N;i++) cin>>C[i];
    vector<int> state(N+1,0);
    ll ans=0;
    for(int s=1;s<=N;s++){
        if(state[s]) continue;
        int cur=s;
        vector<int> path;
        while(state[cur]==0){ state[cur]=1; path.push_back(cur); cur=X[cur]; }
        if(state[cur]==1){
            // cur is on current path -> cycle from cur
            vector<int> cyc;
            bool in=false;
            for(int v: path){ if(v==cur) in=true; if(in) cyc.push_back(v); }
            ll mn=LLONG_MAX;
            for(int v: cyc) mn=min(mn, C[v]);
            ans+=mn;
        }
        for(int v: path) state[v]=2;
    }
    cout<<ans<<"\n";
    return 0;
}
