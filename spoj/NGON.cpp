#include <cstdio>
#include <vector>
using namespace std;
const long long MOD = 1000000007LL;
int main(){
    int t; if(scanf("%d",&t)!=1) return 0;
    while(t--){
        int n; scanf("%d",&n);
        vector<int> a(n);
        long long P=0;
        for(int i=0;i<n;i++){ scanf("%d",&a[i]); P+=a[i]; }
        int j=n-1;
        vector<long long> poly(j+1,0);
        poly[0]=1;
        for(int i=0;i<n;i++){
            long long c1=a[i]%MOD, c2=(long long)a[i]*(a[i]-1)/2 % MOD;
            for(int d=j; d>=0; d--){
                long long v = poly[d];
                if(d>=1) v += poly[d-1]*c1 % MOD;
                if(d>=2) v += poly[d-2]*c2 % MOD;
                poly[d] = v % MOD;
            }
        }
        printf("%lld\n", poly[j] % MOD);
    }
    return 0;
}
