#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static ll gcdll(ll a, ll b){ while(b){ ll t=a%b; a=b; b=t; } return a; }
int main(){
    int T;
    if(scanf("%d",&T)!=1) return 0;
    while(T--){
        ll N,a,b;
        scanf("%lld %lld %lld",&N,&a,&b);
        ll g=gcdll(a,b);
        string s=to_string(N);
        string out;
        out.reserve((size_t)min<ll>(g, 100000000LL)*s.size());
        for(ll i=0;i<g;i++) out += s;
        fwrite(out.data(), 1, out.size(), stdout);
        putchar('\n');
    }
    return 0;
}
