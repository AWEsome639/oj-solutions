#include <cstdio>
#include <vector>
using namespace std;
typedef long long ll;
int main(){
    int c[4], n;
    if(scanf("%d %d %d %d %d",&c[0],&c[1],&c[2],&c[3],&n)!=5)return 0;
    const int MAXS=100005;
    // f[s]：不使用数量限制时的方案数
    vector<ll> f(MAXS,0);
    f[0]=1;
    for(int i=0;i<4;i++)
        for(int s=c[i];s<MAXS;s++) f[s]+=f[s-c[i]];
    while(n--){
        long long d[4]; int s;
        if(scanf("%lld %lld %lld %lld %d",&d[0],&d[1],&d[2],&d[3],&s)!=5) return 0;
        ll ans=0;
        for(int mask=0;mask<16;mask++){
            int bits=__builtin_popcount((unsigned)mask);
            ll used=0; bool ok=true;
            for(int i=0;i<4;i++) if(mask>>i&1){
                used += (d[i]+1)*(ll)c[i];
                if(used>s){ ok=false; break; }
            }
            if(!ok) continue;
            ll rem=s-used;
            if(bits&1) ans -= f[rem];
            else ans += f[rem];
        }
        printf("%lld\n", ans);
    }
    return 0;
}
