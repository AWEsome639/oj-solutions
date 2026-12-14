#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll MOD=998244353;
int popc(int x){ int c=0; while(x){c+=x&1;x>>=1;} return c; }
int main(){
    int n,m; scanf("%d %d",&n,&m);
    vector<int> inMask(n,0), neigh(n,0);
    for(int i=0;i<m;i++){
        int a,b; scanf("%d %d",&a,&b); a--; b--;
        inMask[b]|=1<<a;
        neigh[a]|=1<<b; neigh[b]|=1<<a;
    }
    int N=1<<n;
    vector<char> indep(N,0);
    indep[0]=1;
    for(int mask=1;mask<N;mask++){
        int v=0; while(!(mask&(1<<v))) v++;
        indep[mask]=indep[mask^(1<<v)] && ((neigh[v]&mask)==0);
    }
    vector<ll> g(N,0), h(N,0);
    g[0]=1;
    for(int S=1;S<N;S++){
        ll gs=0, hs=0;
        for(int T=S;T;T=(T-1)&S){
            if(!indep[T]) continue;
            int U=S^T;
            ll gu=g[U];
            gs=(gs+gu)%MOD;
            int r=0;
            for(int v=0;v<n;v++) if(T&(1<<v)) r+=popc(inMask[v]&U);
            hs=(hs+h[U]+gu*r)%MOD;
        }
        g[S]=gs; h[S]=hs;
    }
    printf("%lld\n", h[N-1]%MOD);
    return 0;
}
// Time: O(3^n * n), Memory: O(2^n)
