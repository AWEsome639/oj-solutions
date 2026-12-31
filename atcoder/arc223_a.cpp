#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int N; ll W;
vector<ll> w,v,pre;
int main(){
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int T; if(!(cin>>T)) return 0;
    while(T--){
        cin>>N>>W;
        w.assign(N,0); v.assign(N,0); pre.assign(N+1,0);
        for(int i=0;i<N;i++) cin>>w[i]>>v[i];
        for(int i=1;i<=N;i++) pre[i]=pre[i-1]+v[i-1];
        // f(i,C): items 0..i-1 available, capacity C
        // iterative: walk down from i=N
        int i=N; ll C=W;
        ll ans=0; // best from skips
        // recursive style with explicit stack small (<=60)
        function<ll(int,ll)> f = [&](int i, ll C)->ll{
            if(i==0) return 0;
            if(C<0) return 0;
            if(w[i-1] > C) return f(i-1,C);
            ll skip = pre[i-1];
            ll take = v[i-1] + f(i-1, C - w[i-1]);
            return max(skip, take);
        };
        ans=f(N,W);
        cout<<ans<<"\n";
    }
    return 0;
}
