#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){
    int m;
    if(scanf("%d",&m)!=1) return 0;
    while(m--){
        ll initial; int years, n;
        scanf("%lld %d %d",&initial,&years,&n);
        ll best=0;
        for(int i=0;i<n;i++){
            int type; double rate; ll charge;
            scanf("%d %lf %lld",&type,&rate,&charge);
            ll k=(ll)llround(rate*8192.0);
            ll bal=initial, cum=0;
            for(int y=0;y<years;y++){
                ll interest=bal*k/8192;
                if(type==0){
                    cum+=interest;
                    bal-=charge;
                }else{
                    bal+=interest-charge;
                }
            }
            ll finalFund = (type==0)? (bal+cum) : bal;
            if(finalFund>best) best=finalFund;
        }
        printf("%lld\n",best);
    }
    return 0;
}
