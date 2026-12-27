#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
static int D;
static ll MOD;
static vector<vector<ll>> mul(const vector<vector<ll>>& A, const vector<vector<ll>>& B){
    vector<vector<ll>> C(D, vector<ll>(D, 0));
    for(int i=0;i<D;i++){
        for(int k=0;k<D;k++){
            ll aik=A[i][k];
            if(!aik) continue;
            for(int j=0;j<D;j++){
                C[i][j] += aik * B[k][j];
            }
        }
        for(int j=0;j<D;j++) C[i][j] %= MOD;
    }
    return C;
}
static vector<ll> mulVec(const vector<vector<ll>>& A, const vector<ll>& v){
    vector<ll> r(D, 0);
    for(int i=0;i<D;i++){
        ll s=0;
        for(int j=0;j<D;j++) s += A[i][j]*v[j];
        r[i]=s%MOD;
    }
    return r;
}
static ll prefixSum(ull N, int k, const vector<ll>& b, const vector<ll>& c){
    if(N==0) return 0;
    if(N <= (ull)k){
        ll s=0;
        for(ull i=0;i<N;i++){ s += b[i]; if(s>=MOD) s%=MOD; }
        return s%MOD;
    }
    D=k+1;
    vector<vector<ll>> M(D, vector<ll>(D,0));
    for(int j=0;j<k;j++){ M[0][j]=c[j]%MOD; M[k][j]=c[j]%MOD; }
    for(int i=0;i<k-1;i++) M[i+1][i]=1%MOD;
    M[k][k]=1%MOD;
    vector<ll> v(D,0);
    for(int i=0;i<k;i++) v[i]=b[k-1-i]%MOD;
    ll s=0; for(int i=0;i<k;i++){ s += b[i]; s%=MOD; }
    v[k]=s;
    ull e=N-(ull)k;
    while(e>0){
        if(e&1ULL) v=mulVec(M,v);
        e>>=1;
        if(e) M=mul(M,M);
    }
    return v[k]%MOD;
}
int main(){
    int C;
    if(scanf("%d",&C)!=1) return 0;
    while(C--){
        int k; scanf("%d",&k);
        vector<ll> b(k), c(k);
        for(int i=0;i<k;i++) scanf("%lld",&b[i]);
        for(int i=0;i<k;i++) scanf("%lld",&c[i]);
        ull m,n; ll p;
        scanf("%llu %llu %lld",&m,&n,&p);
        MOD=p;
        if(p==1){ printf("0\n"); continue; }
        ll sn=prefixSum(n,k,b,c);
        ll sm=prefixSum(m-1,k,b,c);
        ll ans=(sn-sm)%MOD;
        if(ans<0) ans+=MOD;
        printf("%lld\n", ans);
    }
    return 0;
}
