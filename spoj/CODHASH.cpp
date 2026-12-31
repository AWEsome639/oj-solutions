#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;
static const int MOD = 1000000007;
static const int MAXN = 1005;
static long long fact[MAXN], inv_fact[MAXN], pow2[MAXN];
static long long pw(long long b, long long e, long long m){
    long long r=1%m; b%=m;
    while(e>0){ if(e&1) r=r*b%m; b=b*b%m; e>>=1; }
    return r;
}
int main(){
    fact[0]=1; for(int i=1;i<MAXN;i++) fact[i]=fact[i-1]*(long long)i%MOD;
    inv_fact[MAXN-1]=pw(fact[MAXN-1],MOD-2,MOD);
    for(int i=MAXN-2;i>=0;i--) inv_fact[i]=inv_fact[i+1]*(long long)(i+1)%MOD;
    pow2[0]=1; for(int i=1;i<MAXN;i++) pow2[i]=pow2[i-1]*2%MOD;
    int T; if(scanf("%d",&T)!=1) return 0;
    vector<int> ones;
    while(T--){
        int n,m; scanf("%d %d",&n,&m);
        ones.clear(); ones.reserve((size_t)m);
        for(int i=0;i<m;i++){ int x; scanf("%d",&x); ones.push_back(x); }
        sort(ones.begin(), ones.end());
        int Z=n-m;
        long long res=fact[Z];
        long long dyn=1;
        // blocks of zeros
        int blocks[1005]; int nb=0;
        int prev=0;
        for(int i=0;i<m;i++){
            int gap=ones[(size_t)i]-prev-1;
            if(gap>0){
                bool interior=(prev!=0)&&(i<m); // between two ones
                blocks[nb++]=gap;
                if(interior) dyn=dyn*pow2[gap-1]%MOD;
            }
            prev=ones[(size_t)i];
        }
        int tail=n-prev;
        if(tail>0) blocks[nb++]=tail;
        for(int i=0;i<nb;i++) res=res*inv_fact[blocks[i]]%MOD;
        res=res*dyn%MOD;
        printf("%lld\n", res%MOD);
    }
    return 0;
}
