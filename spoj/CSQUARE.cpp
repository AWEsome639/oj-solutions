#include <cstdio>
typedef long long ll;
int main(){
    int T;if(scanf("%d",&T)!=1)return 0;
    while(T--){
        ll a,m;char bs[300];
        if(scanf("%lld %299s %lld",&a,bs,&m)!=3)break;
        if(m==1){printf("0\n");continue;}
        a%=m;
        ll r=1%m;
        for(int i=0;bs[i];i++){
            ll d=bs[i]-'0';
            ll t=r*r%m;          /* r^2 */
            r=t*r%m;             /* r^3 */
            if(d==1)r=r*a%m;
            else if(d==2){ll u=a*a%m;r=r*u%m;}
        }
        printf("%lld\n",r);
    }
    return 0;
}
