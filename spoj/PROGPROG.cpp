#include <cstdio>
#include <vector>
using namespace std;
static const int MOD = 100000007;
static const int MAXN = 1000005;
static int spf[MAXN];
int main(){
    int T; if(scanf("%d",&T)!=1) return 0;
    vector<int> qs((size_t)T); int mx=1;
    for(int i=0;i<T;i++){ scanf("%d",&qs[(size_t)i]); if(qs[(size_t)i]>mx) mx=qs[(size_t)i]; }
    for(int i=2;i<=mx;i++) if(!spf[i]) for(long long j=(long long)i;j<=mx;j+=i) if(!spf[j]) spf[(int)j]=i;
    vector<int> pre((size_t)mx+1,0), ans((size_t)mx+1,0);
    vector<int> divs; divs.reserve(512);
    for(int w=2;w<=mx;w++){
        divs.clear(); divs.push_back(1);
        int x=w;
        while(x>1){
            int p=spf[x], e=0;
            while(x%p==0){x/=p;e++;}
            size_t sz=divs.size(); long long cur=1;
            for(int k=1;k<=e;k++){ cur*=p; for(size_t t=0;t<sz;t++) divs.push_back((int)(divs[t]*cur)); }
        }
        // sort divisors ascending
        for(size_t i=1;i<divs.size();i++){ int v=divs[i]; size_t j=i; while(j>0 && divs[j-1]>v){ divs[j]=divs[j-1]; j--; } divs[j]=v; }
        long long Tw=0, cum=0; // cum = sum of f(w,d) for d < current c
        for(size_t i=0;i<divs.size();i++){
            int c=divs[i];
            long long f=pre[c];
            if(c==1) f+=1;
            f%=MOD;
            Tw+=f;
            long long uc=cum%MOD;
            cum+=f;
            pre[c]=(int)((pre[c]+uc)%MOD);
            (void)uc;
        }
        ans[w]=(int)(Tw%MOD);
    }
    for(int i=0;i<T;i++) printf("%d\n", ans[(size_t)qs[(size_t)i]]);
    return 0;
}
