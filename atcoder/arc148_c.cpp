#include <cstdio>
#include <vector>
typedef long long ll;
int main(){
    int N, Q;
    if(scanf("%d %d",&N,&Q)!=2) return 0;
    std::vector<int> par(N+1,0), ch(N+1,0);
    for(int i=2;i<=N;i++){ scanf("%d",&par[i]); ch[par[i]]++; }
    std::vector<char> inS(N+1, 0);
    for(int qi=0; qi<Q; qi++){
        int M; scanf("%d",&M);
        std::vector<int> vs(M);
        for(int i=0;i<M;i++){ scanf("%d",&vs[i]); inS[vs[i]]=1; }
        ll c=0, sumCh=0;
        for(int i=0;i<M;i++){
            int v=vs[i];
            sumCh += ch[v];
            if(v!=1 && inS[par[v]]) c++;
        }
        printf("%lld\n", (ll)M + sumCh - 2*c);
        for(int i=0;i<M;i++) inS[vs[i]]=0;
    }
    return 0;
}
