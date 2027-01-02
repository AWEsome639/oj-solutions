#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll BIG = (ll)4e18;
int main(){
    int N;
    if(scanf("%d",&N)!=1) return 0;
    ll add=0, lo=-BIG, hi=BIG;
    for(int i=0;i<N;i++){
        ll a,t; scanf("%lld %lld",&a,&t);
        if(t==1){ add+=a; lo+=a; hi+=a; }
        else if(t==2){
            if(a>=hi){ lo=a; hi=a; }
            else if(a>lo) lo=a;
        }
        else {
            if(a<hi) hi=a;
        }
    }
    int Q; scanf("%d",&Q);
    for(int i=0;i<Q;i++){
        ll x; scanf("%lld",&x);
        ll v=x+add;
        if(v<lo) v=lo;
        if(v>hi) v=hi;
        printf("%lld\n",v);
    }
    return 0;
}
