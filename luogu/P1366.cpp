#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;
int main(){
    int T; if(scanf("%d",&T)!=1)return 0;
    while(T--){
        int n,m;
        if(scanf("%d %d",&n,&m)!=2) return 0;
        vector<long long> a(n), b(m);
        for(int i=0;i<n;i++){ if(scanf("%lld",&a[i])!=1) return 0; }
        for(int i=0;i<m;i++){ if(scanf("%lld",&b[i])!=1) return 0; }
        long long xr=0;
        for(int i=0;i<n;i++){
            auto range=equal_range(b.begin(), b.end(), a[i]);
            long long c=range.second-range.first;
            xr ^= c;
        }
        printf("%lld\n", xr);
    }
    return 0;
}
