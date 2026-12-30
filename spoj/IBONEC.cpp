#include <cstdio>
using namespace std;
typedef long long ll;
static const ll MOD=1000000007LL;
static ll M[5][5], R[5][5], T5[5][5], V[5];
static void mm(ll A[5][5], ll B[5][5]){
    for(int i=0;i<5;i++)for(int j=0;j<5;j++) T5[i][j]=0;
    for(int i=0;i<5;i++)for(int k=0;k<5;k++){ if(!A[i][k]) continue; ll a=A[i][k];
        for(int j=0;j<5;j++) T5[i][j]=(T5[i][j]+a*B[k][j])%MOD; }
    for(int i=0;i<5;i++)for(int j=0;j<5;j++) A[i][j]=T5[i][j];
}
int main(){
    int T; if(scanf("%d",&T)!=1) return 0;
    while(T--){
        unsigned long long N; scanf("%llu",&N);
        // base state at n=4: v4=5,v3=3,v2=2,v1=1, S=11
        for(int i=0;i<5;i++) for(int j=0;j<5;j++){ M[i][j]=0; R[i][j]=(i==j); }
        M[0][0]=1; M[0][1]=1; M[0][3]=1;
        M[1][0]=1; M[2][1]=1; M[3][2]=1;
        M[4][0]=1; M[4][1]=1; M[4][3]=1; M[4][4]=1;
        unsigned long long e = N-4;
        while(e){
            if(e&1ULL) mm(R,M);
            mm(M,M);
            e>>=1;
        }
        V[0]=5; V[1]=3; V[2]=2; V[3]=1; V[4]=11;
        ll ans=0;
        for(int j=0;j<5;j++) ans=(ans+R[4][j]*V[j])%MOD;
        printf("%lld\n", ans%MOD);
    }
    return 0;
}
