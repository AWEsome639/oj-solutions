#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static ll gcdll(ll a,ll b){ while(b){ ll t=a%b; a=b; b=t; } return a; }

int main(){
    int T;
    if(scanf("%d",&T)!=1) return 0;
    while(T--){
        ll cnt[10]={0};
        for(int d=2;d<=9;d++) scanf("%lld",&cnt[d]);
        ll total=0; for(int d=2;d<=9;d++) total+=cnt[d];
        if(total==0){ printf("1\n"); continue; }
        // subset data: sum of counts and lcm of digits
        ll subSum[256]={0}, subLcm[256]={1};
        for(int m=1;m<256;m++){
            int low=m&-m, d=__builtin_ctz((unsigned)low)+2; // digit index 2..9
            int pm=m^low;
            subSum[m]=subSum[pm]+cnt[d];
            ll g=gcdll(subLcm[pm],(ll)d);
            subLcm[m]=subLcm[pm]/g*(ll)d;
        }
        ll answer=-1;
        for(ll L=total; L<=total+3000 && answer<0; ++L){
            bool ok=true;
            for(int m=1;m<256;m++){
                if(subSum[m] > L - L/subLcm[m]){ ok=false; break; }
            }
            if(!ok) continue;
            // the most significant position L must hold a real digit
            for(int d=2;d<=9 && answer<0;d++){
                if(cnt[d]==0) continue;
                if(L % (ll)d == 0) continue;
                ll Lm1=L-1;
                bool good=true;
                for(int m=1;m<256;m++){
                    ll need=subSum[m] - ((m>>(d-2))&1 ? 1 : 0);
                    if(need > Lm1 - Lm1/subLcm[m]){ good=false; break; }
                }
                if(good) answer=L;
            }
        }
        printf("%lld\n",answer);
    }
    return 0;
}
