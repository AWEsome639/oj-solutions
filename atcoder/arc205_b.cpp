#include <bits/stdc++.h>
using namespace std;
int main(){
    int N, M;
    if(scanf("%d %d", &N, &M)!=2) return 0;
    vector<int> deg(N+1, 0);
    for(int i=0;i<M;i++){
        int u,v; scanf("%d %d", &u, &v);
        deg[u]^=1; deg[v]^=1;
    }
    long long tot = (long long)N*(N-1)/2;
    int t = (N-1)&1;
    long long D = 0;
    for(int v=1; v<=N; v++) if((deg[v]&1)!=t) D++;
    printf("%lld\n", tot - D/2);
    return 0;
}
