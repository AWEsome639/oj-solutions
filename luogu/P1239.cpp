#include <cstdio>
using namespace std;
typedef long long ll;
int main(){
    ll n; if(scanf("%lld",&n)!=1)return 0;
    ll cnt[10]={0};
    for(ll p=1;p<=n;p*=10){
        ll high=n/(p*10), cur=(n/p)%10, low=n%p;
        for(int d=0;d<=9;d++){
            if(d==0){
                if(high==0) continue;
                cnt[d] += (high-1)*p;
                if(cur>0) cnt[d]+=p;
                else if(cur==0) cnt[d]+=low+1;
            } else {
                cnt[d] += high*p;
                if(cur>d) cnt[d]+=p;
                else if(cur==d) cnt[d]+=low+1;
            }
        }
    }
    for(int d=0;d<=9;d++) printf("%lld\n", cnt[d]);
    return 0;
}
