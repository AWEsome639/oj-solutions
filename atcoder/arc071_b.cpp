#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll MOD=1000000007LL;
int main(){
    int n,m;
    if(scanf("%d %d",&n,&m)!=2) return 0;
    vector<ll> x(n),y(m);
    for(int i=0;i<n;i++) scanf("%lld",&x[i]);
    for(int i=0;i<m;i++) scanf("%lld",&y[i]);
    ll sx=0, sy=0;
    for(int i=0;i<n;i++){ ll coef=(2LL*i-(n-1))%MOD; sx=(sx+((x[i]%MOD)*coef))%MOD; }
    for(int i=0;i<m;i++){ ll coef=(2LL*i-(m-1))%MOD; sy=(sy+((y[i]%MOD)*coef))%MOD; }
    sx=(sx%MOD+MOD)%MOD; sy=(sy%MOD+MOD)%MOD;
    printf("%lld\n",sx*sy%MOD);
    return 0;
}
