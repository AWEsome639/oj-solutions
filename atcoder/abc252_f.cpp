#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){
    int N; ll L;
    if(scanf("%d %lld",&N,&L)!=2) return 0;
    priority_queue<ll,vector<ll>,greater<ll>> pq;
    ll sum=0;
    for(int i=0;i<N;i++){ ll a; scanf("%lld",&a); pq.push(a); sum+=a; }
    if(L-sum>0) pq.push(L-sum);
    ll ans=0;
    while(pq.size()>1){
        ll x=pq.top(); pq.pop();
        ll y=pq.top(); pq.pop();
        ans+=x+y;
        pq.push(x+y);
    }
    printf("%lld\n",ans);
    return 0;
}
