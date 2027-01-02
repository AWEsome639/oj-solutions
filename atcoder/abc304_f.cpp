#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll MOD=998244353;
ll pw(ll a,ll e){ ll r=1; a%=MOD; while(e){ if(e&1) r=r*a%MOD; a=a*a%MOD; e>>=1;} return r; }
int main(){
    int N; if(scanf("%d",&N)!=1) return 0;
    static char buf[100005]; scanf("%s",buf);
    string S(buf);
    vector<int> divs;
    for(int d=1;d<N;d++) if(N%d==0) divs.push_back(d);
    map<int,ll> g;
    ll ans=0;
    for(int M: divs){
        vector<char> bad(M,0);
        for(int i=0;i<N;i++) if(S[i]=='.') bad[i%M]=1;
        int free_=0;
        for(int r=0;r<M;r++) if(!bad[r]) free_++;
        ll f=pw(2,free_);
        ll sub=0;
        for(int d: divs){
            if(d>=M) break;
            if(M%d==0){ sub=(sub+g[d])%MOD; }
        }
        g[M]=((f-sub)%MOD+MOD)%MOD;
        ans=(ans+g[M])%MOD;
    }
    printf("%lld\n",ans);
    return 0;
}
