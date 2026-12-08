#include <cstdio>
using namespace std;
typedef long long ll;
const ll MOD=1000000007;
ll C[2005][2005];
ll fact[2005];
int main(){
    int a,b,c,d,k;
    if(scanf("%d %d %d %d %d",&a,&b,&c,&d,&k)!=5)return 0;
    int N=2000;
    for(int i=0;i<=N;i++){
        C[i][0]=1;
        for(int j=1;j<=i;j++) C[i][j]=(C[i-1][j-1]+C[i-1][j])%MOD;
    }
    fact[0]=1;
    for(int i=1;i<=N;i++) fact[i]=fact[i-1]*i%MOD;
    // 上半 a×b、下半 (a+c)×d
    ll ans=0;
    for(int i=0;i<=k;i++){
        int j=k-i;
        if(i>a||i>b) continue;
        if(j>a+c||j>d) continue;
        ll t1=C[a][i]*C[b][i]%MOD*fact[i]%MOD;
        ll t2=C[a+c][j]*C[d][j]%MOD*fact[j]%MOD;
        ans=(ans+t1*t2)%MOD;
    }
    printf("%lld\n", ans);
    return 0;
}
