#include <cstdio>
typedef long long ll;
int main(){
    ll t,N; if(scanf("%lld %lld",&t,&N)!=2) return 0;
    ll q=100+t;
    ll lo=0, hi=(ll)2e11;
    while(lo<hi){
        ll mid=lo+(hi-lo)/2;
        ll cnt=(100*(mid+1)-1)/q;
        if(mid-cnt>=N) hi=mid; else lo=mid+1;
    }
    printf("%lld\n", lo);
    return 0;
}
