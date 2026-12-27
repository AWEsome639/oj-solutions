#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){
    int T,Q;
    while(scanf("%d %d",&T,&Q)==2 && (T||Q)){
        vector<ll> t(T);
        for(int i=0;i<T;i++) scanf("%lld",&t[i]);
        ll g=0;
        for(int i=1;i<T;i++) g=__gcd(g, llabs(t[i]-t[0]));
        string out;
        out.reserve(Q);
        for(int qi=0;qi<Q;qi++){
            ll S,D; scanf("%lld %lld",&S,&D);
            bool ok=false;
            if(T==1){
                ok = (D==S) || (D+S==2*t[0]);
            } else {
                ll m=2*g;
                ll a=(D-S)%m; if(a<0) a+=m;
                ll b=(D+S-2*t[0])%m; if(b<0) b+=m;
                ok = (a==0) || (b==0);
            }
            if(qi) out += ' ';
            out += ok?'Y':'N';
        }
        printf("%s\n", out.c_str());
    }
    return 0;
}
