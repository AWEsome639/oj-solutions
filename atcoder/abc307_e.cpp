#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll MOD=998244353;
int main(){
    ios::sync_with_stdio(false); cin.tie(nullptr);
    ll N,M; 
    if(!(cin>>N>>M)) return 0;
    M%=MOD;
    ll a=1,b=0; // a: last == color1, b: last != color1
    for(ll i=2;i<=N;i++){
        ll na=b;
        ll nb=(a*((M-1+MOD)%MOD) + b*((M-2+MOD)%MOD))%MOD;
        a=na%MOD; b=nb;
    }
    ll ans=(M%MOD)*(b%MOD)%MOD;
    cout<<ans%MOD<<"\n";
    return 0;
}
