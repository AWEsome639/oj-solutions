#include <cstdio>
#include <vector>
using namespace std;
int main(){
    int n,q; scanf("%d %d",&n,&q);
    vector<long long> sum(q+1,0);
    vector<char> in(n+1,0);
    vector<long long> start(n+1,0), ans(n+1,0);
    long long sz=0;
    for(int t=1;t<=q;t++){
        int x; scanf("%d",&x);
        if(in[x]){ in[x]=0; sz--; ans[x]+= sum[t-1]-start[x]; }
        else { in[x]=1; sz++; start[x]=sum[t-1]; }
        sum[t]=sum[t-1]+sz;
    }
    for(int i=1;i<=n;i++) if(in[i]) ans[i]+= sum[q]-start[i];
    for(int i=1;i<=n;i++) printf("%lld%c", ans[i], i==n?'\n':' ');
    return 0;
}
