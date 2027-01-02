#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
ll pairsum(vector<ll>& v){
    sort(v.begin(),v.end());
    ll s=0,n=v.size(),pre=0;
    for(ll i=0;i<n;i++){ s+= v[i]*i - pre; pre+=v[i]; }
    return s;
}
int main(){
    int N; if(scanf("%d",&N)!=1) return 0;
    vector<ll> u[2],v[2];
    for(int i=0;i<N;i++){
        ll x,y; scanf("%lld %lld",&x,&y);
        int p=(int)(((x+y)%2+2)%2);
        u[p].push_back(x+y); v[p].push_back(x-y);
    }
    ll ans=0;
    for(int p=0;p<2;p++){
        ans+=pairsum(u[p]);
        ans+=pairsum(v[p]);
    }
    printf("%lld\n",ans/2);
    return 0;
}
