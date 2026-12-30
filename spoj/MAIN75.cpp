#include <cstdio>
static const long long MOD=1000000007LL;
static long long f[502][502];
int main(){
    int T; if(scanf("%d",&T)!=1) return 0;
    int qN[12], qH[12], Hmax=0;
    for(int i=0;i<T;i++){ scanf("%d %d",&qN[i],&qH[i]); if(qH[i]>Hmax) Hmax=qH[i]; }
    for(int n=0;n<=500;n++) f[0][n]=(n<=1)?1:0;
    for(int h=1;h<=Hmax;h++){
        f[h][0]=1;
        for(int n=1;n<=500;n++){
            const long long *p=f[h-1];
            long long s=0;
            for(int l=0;l<n;l++){
                s += p[l]*p[n-1-l]%MOD;
                if(s>=MOD) s-=MOD;
            }
            f[h][n]=s;
        }
    }
    for(int i=0;i<T;i++){
        long long a=f[qH[i]][qN[i]];
        long long b=(qH[i]==0)?0:f[qH[i]-1][qN[i]];
        long long ans=(a-b)%MOD; if(ans<0) ans+=MOD;
        printf("%lld\n", ans);
    }
    return 0;
}
