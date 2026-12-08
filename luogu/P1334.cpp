#include <cstdio>
#include <queue>
#include <vector>
using namespace std;
typedef long long ll;
int main(){
    int n; if(scanf("%d",&n)!=1)return 0;
    priority_queue<ll, vector<ll>, greater<ll>> pq;
    for(int i=0;i<n;i++){ ll x; if(scanf("%lld",&x)!=1) return 0; pq.push(x); }
    ll ans=0;
    while(pq.size()>1){
        ll a=pq.top(); pq.pop();
        ll b=pq.top(); pq.pop();
        ans+=a+b;
        pq.push(a+b);
    }
    printf("%lld\n", ans);
    return 0;
}
