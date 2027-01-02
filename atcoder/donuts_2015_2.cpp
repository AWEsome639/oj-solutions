#include <cstdio>
#include <vector>
#include <algorithm>
int main(){
    int N,M; if(scanf("%d %d",&N,&M)!=2) return 0;
    std::vector<int> A(N); for(int i=0;i<N;i++) scanf("%d",&A[i]);
    std::vector<int> B(M); std::vector<std::vector<int> > C(M);
    for(int i=0;i<M;i++){ int c; scanf("%d %d",&B[i],&c); C[i].resize(c); for(int j=0;j<c;j++){ scanf("%d",&C[i][j]); C[i][j]--; } }
    long long best=0;
    for(int mask=0; mask<(1<<N); mask++){
        if(__builtin_popcount(mask)!=9) continue;
        long long tot=0;
        for(int i=0;i<N;i++) if(mask>>i&1) tot+=A[i];
        for(int i=0;i<M;i++){ int cnt=0; for(int x: C[i]) if(mask>>x&1) cnt++; if(cnt>=3) tot+=B[i]; }
        if(tot>best) best=tot;
    }
    printf("%lld\n", best);
    return 0;
}
