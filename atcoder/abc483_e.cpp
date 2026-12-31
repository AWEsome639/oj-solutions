#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int N,M;
char S[200005][8];
ll pw[8];
int main(){
    scanf("%d %d",&N,&M);
    for(int i=0;i<N;i++) scanf("%s",S[i]);
    if(M<=2){ printf("%lld\n",(ll)N*(N-1)/2); return 0; }
    pw[0]=1; for(int i=1;i<8;i++) pw[i]=pw[i-1]*27;
    int full=(1<<M)-1, t0=M-2;
    vector<vector<unsigned long long>> code(full+1);
    for(int m=0;m<=full;m++) code[m].assign(N,0);
    for(int i=0;i<N;i++) for(int m=1;m<=full;m++){ int b=m&-m, p=__builtin_ctz(b);
        code[m][i] = code[m^b][i] + (unsigned long long)(S[i][p]-'a')*pw[p]; }
    vector<ll> f(full+1,0);
    for(int m=0;m<=full;m++){ if(__builtin_popcount(m)<t0) continue; auto&v=code[m]; sort(v.begin(),v.end());
        ll s=0,run=1; for(int i=1;i<N;i++){ if(v[i]==v[i-1]) run++; else { s+=run*(run-1)/2; run=1; } } s+=run*(run-1)/2; f[m]=s; }
    ll ans=0;
    for(int m=0;m<=full;m++){ if(__builtin_popcount(m)<t0) continue;
        ll g=0; int rem=full^m;
        for(int t=rem;;t=(t-1)&rem){ int k=__builtin_popcount(t); ll val=f[m|t]; g += (k%2? -val: val); if(t==0) break; }
        ans+=g; }
    printf("%lld\n",ans);
    return 0;
}
