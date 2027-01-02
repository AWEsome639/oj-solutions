#include <bits/stdc++.h>
using namespace std;
static const long long MOD=1000000007LL;
long long pw(long long b,long long e){ long long r=1; b%=MOD; while(e){ if(e&1) r=r*b%MOD; b=b*b%MOD; e>>=1;} return r; }
int main(){
    int N;
    if(scanf("%d",&N)!=1) return 0;
    vector<int> A(N);
    int mx=0;
    for(int i=0;i<N;i++){ scanf("%d",&A[i]); mx=max(mx,A[i]); }
    if(A[0]!=0){ printf("0\n"); return 0; }
    vector<long long> cnt(N+2,0);
    for(int i=0;i<N;i++){
        if(A[i]>N-1 || (i>0 && A[i]==0)){ printf("0\n"); return 0; }
        cnt[A[i]]++;
    }
    if(cnt[0]!=1){ printf("0\n"); return 0; }
    for(int d=1;d<=mx;d++) if(cnt[d]==0){ printf("0\n"); return 0; }
    long long ans=1;
    for(int d=0;d<=mx;d++){
        long long c=cnt[d];
        if(c>=2) ans = ans * pw(2, c*(c-1)/2) % MOD;
        if(d>=1) ans = ans * pw((pw(2,cnt[d-1])-1+MOD)%MOD, cnt[d]) % MOD;
    }
    printf("%lld\n", ans);
    return 0;
}
