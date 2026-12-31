#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static int p[500005];
static int cyc[500005];
int main(){
    int N; ll A,B; int C,D;
    if(scanf("%d %lld %lld %d %d",&N,&A,&B,&C,&D)!=5) return 0;
    for(int i=1;i<=N;i++) scanf("%d",&p[i]);
    // cycle lengths
    for(int i=1;i<=N;i++) cyc[i]=0;
    for(int i=1;i<=N;i++){
        if(cyc[i]) continue;
        int len=0, j=i;
        while(!cyc[j]){ cyc[j]=-i; j=p[j]; len++; }   // mark with -start
        j=i; int start=i;
        while(cyc[j]<0){ cyc[j]=len; j=p[j]; }
        (void)start;
    }
    ll L=1;
    for(int i=C+1;i<=N-D;i++){
        ll g=__gcd(L,(ll)cyc[i]);
        if(cyc[i]/g==0){ continue; }
        // L * (cyc/g) with overflow guard
        ll part=(ll)cyc[i]/g;
        if(L > B/part){ L=B+1; break; }
        L*=part;
        if(L>B){ L=B+1; break; }
    }
    if(L>B){ printf("0\n"); return 0; }
    auto f=[&](ll x)->ll{ if(x<0) return 0; return x/L+1; };
    printf("%lld\n", f(B-1)-f(A-2));
    return 0;
}
