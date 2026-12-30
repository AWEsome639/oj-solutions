#include <cstdio>
#include <cstring>
#include <vector>
using namespace std;
static int bit[200005], n;
static void add(int i,int v){ for(;i<=n;i+=i&-i) bit[i]+=v; }
static int kth(int k){ /* smallest idx with prefix sum >= k */
    int idx=0; int bitmask=1; while((bitmask<<1)<=n) bitmask<<=1;
    for(int step=bitmask; step; step>>=1){
        int nxt=idx+step;
        if(nxt<=n && bit[nxt] < k){ idx=nxt; k-=bit[nxt]; }
    }
    return idx+1;
}
int main(){
    int T; if(scanf("%d",&T)!=1) return 0;
    vector<int> w, res;
    while(T--){
        scanf("%d",&n);
        w.assign(n+1,0); res.assign(n+1,0);
        for(int i=1;i<=n;i++) scanf("%d",&w[i]);
        memset(bit,0,sizeof(int)*(n+2));
        for(int i=1;i<=n;i++) add(i,1);
        for(int i=n;i>=1;i--){
            /* pick (w[i]+1)-th largest unused = (total - w[i])-th smallest */
            int total=i;
            int k = total - w[i];
            if(k<1) k=1;
            int pos = kth(k);
            res[i]=pos;
            add(pos,-1);
        }
        for(int i=1;i<=n;i++){ if(i>1) printf(" "); printf("%d",res[i]); }
        printf("\n");
    }
    return 0;
}
