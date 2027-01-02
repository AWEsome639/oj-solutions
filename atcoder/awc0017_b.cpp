#include <bits/stdc++.h>
using namespace std;
int main(){
    int N,M; if(scanf("%d %d",&N,&M)!=2) return 0;
    vector<long long> A(N+2,0), df(N+3,0);
    for(int i=1;i<=N;i++) scanf("%lld",&A[i]);
    for(int j=0;j<M;j++){ int b; scanf("%d",&b); int l=max(1,b-1), r=min(N,b+1); df[l]+=1; df[r+1]-=1; }
    long long cur=0;
    for(int i=1;i<=N;i++){ cur+=df[i]; printf("%lld", A[i]+cur); putchar(i<N?' ':'\n'); }
    return 0;
}
