#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){
    const ll MOD=1000000003LL;
    const int MAXN=1000000;
    static int g[MAXN+1];
    ll run=0;
    g[0]=0;
    for(ll i=1;i<=MAXN;i++){
        ll t=(i*(i+1)/2)%MOD;
        ll f=(t*t)%MOD;
        run += f; if(run>=MOD) run-=MOD;
        g[i]=(int)run;
    }
    int T;
    if(scanf("%d",&T)!=1) return 0;
    string out;
    out.reserve((size_t)T*11);
    while(T--){
        int n; scanf("%d",&n);
        out += to_string(g[n]);
        out += '\n';
    }
    fputs(out.c_str(), stdout);
    return 0;
}
