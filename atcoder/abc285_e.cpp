#include <cstdio>
#include <vector>
#include <algorithm>
typedef long long ll;
int main(){
    int N;
    if(scanf("%d",&N)!=1) return 0;
    std::vector<ll> A(N+1);
    for(int i=1;i<=N;i++) scanf("%lld",&A[i]);
    std::vector<ll> g(N+2, 0);
    for(int k=1;k<=N;k++){
        ll s=0;
        for(int d=1;d<=k;d++){
            int id = d < (k+1-d) ? d : (k+1-d);
            s += A[id];
        }
        g[k]=s;
    }
    std::vector<ll> f(N+3, -1);
    f[1]=0;
    for(int i=2;i<=N+1;i++){
        ll best = -1;
        for(int k=0;k<=i-2;k++){
            ll cand = f[i-1-k] + g[k];
            if(cand > best) best = cand;
        }
        f[i]=best;
    }
    printf("%lld\n", f[N+1]);
    return 0;
}
