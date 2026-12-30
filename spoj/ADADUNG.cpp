#include <cstdio>
#include <vector>
static const int MOD=1000000007;
int main(){int T; if(scanf("%d",&T)!=1) return 0;
    std::vector<int> q(T); int mx=0;
    for(int i=0;i<T;i++){ if(scanf("%d",&q[i])!=1) return 0; if(q[i]>mx) mx=q[i]; }
    std::vector<int> D((size_t)mx+2, 0);
    D[0]=1; if(mx>=1) D[1]=0;
    for(int n=2;n<=mx;n++) D[n]=(int)((long long)(n-1)*((long long)D[n-1]+D[n-2])%MOD);
    for(int i=0;i<T;i++) printf("%d\n", D[q[i]]);
    return 0;}
