#include <bits/stdc++.h>
int main(){
    int N; long long Z,W;
    if(scanf("%d %lld %lld",&N,&Z,&W)!=3) return 0;
    std::vector<long long> a(N+2);
    for(int i=1;i<=N;i++) scanf("%lld",&a[i]);
    const long long NEG=-(1LL<<62), POS=(1LL<<62);
    std::vector<long long> B(N+2,0), A(N+2,0), sufA(N+3,NEG), sufB(N+3,POS);
    for(int i=N;i>=1;i--){
        long long c = (i>=2? a[i-1] : W);
        long long term = llabs(a[N]-c);
        long long mx = std::max(term, sufA[i+1]);
        long long mn = std::min(term, sufB[i+1]);
        B[i]=mx; A[i]=mn;
        sufA[i]=std::max(A[i], sufA[i+1]);
        sufB[i]=std::min(B[i], sufB[i+1]);
    }
    printf("%lld\n",B[1]);
    return 0;
}
