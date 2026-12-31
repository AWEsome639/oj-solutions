#include <bits/stdc++.h>
using namespace std;
const long long MOD=998244353;
const int MAXN=4000005;
long long fact[MAXN], inv_fact[MAXN];
long long pw(long long a,long long e){long long r=1%MOD;a%=MOD;while(e){if(e&1)r=r*a%MOD;a=a*a%MOD;e>>=1;}return r;}
long long C(long long n,long long k){ if(k<0||k>n) return 0; return fact[n]*inv_fact[k]%MOD*inv_fact[n-k]%MOD; }
int main(){
    int A,B,Cc,D; scanf("%d %d %d %d",&A,&B,&Cc,&D);
    int tot=A+B+Cc+D;
    fact[0]=1; for(int i=1;i<=tot;i++) fact[i]=fact[i-1]*i%MOD;
    inv_fact[tot]=pw(fact[tot],MOD-2);
    for(int i=tot;i>=1;i--) inv_fact[i-1]=inv_fact[i]*i%MOD;
    long long ans=0;
    for(int k=0;k<=Cc;k++){
        long long t=C(A+B+k,B)*C(Cc-k+D-1,D-1)%MOD;
        ans=(ans+t)%MOD;
    }
    printf("%lld\n",ans);
    return 0;
}
