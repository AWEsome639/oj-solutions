#include <bits/stdc++.h>
using namespace std;
const long long MOD=1000000007;
int main(){
    long long L,R; if(scanf("%lld %lld",&L,&R)!=2)return 0;
    long long ans=0, lo=1;
    for(int d=1;d<=19;d++){
        if(lo>R)break;
        long long hi;
        if(d>=19) hi=R;
        else hi=min(R, lo*10-1);
        long long a=max(L,lo), b=hi;
        if(a<=b){
            __int128 s=(__int128)(a+b)*(b-a+1)/2;
            ans=(ans+(long long)(s%MOD)*(long long)d)%MOD;
        }
        lo*=10;
    }
    printf("%lld\n",ans);
    return 0;
}
