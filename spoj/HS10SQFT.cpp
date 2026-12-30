#include <cstdio>
#include <cmath>
#include <vector>
using namespace std;
typedef unsigned long long ull;
static bool issq(ull x, ull &r){
    if(x==0){ r=0; return true; }
    long double s = sqrtl((long double)x);
    ull t = (ull)(s+0.5L);
    for(long long d=-2; d<=2; ++d){
        long long cand = (long long)t + d;
        if(cand < 0) continue;
        if((ull)cand*(ull)cand == x){ r=(ull)cand; return true; }
    }
    return false;
}
int main(){
    int T;
    if(scanf("%d",&T)!=1) return 0;
    for(int cs=1; cs<=T; ++cs){
        ull n; scanf("%llu",&n);
        printf("Case #%d:\n", cs);
        vector<pair<ull,ull> > res;
        for(ull a=2;; ++a){
            ull da = a*a - 1;
            if((__int128)da*da > (__int128)n) break;
            if(n % da) continue;
            ull q = n/da, b2 = q + 1, b;
            if(!issq(b2,b)) continue;
            if(b < a) continue;
            res.push_back(make_pair(a,b));
        }
        if(res.empty()) printf("For n=%llu there is no almost square factorisation.\n", n);
        else{
            printf("%llu", n);
            for(size_t i=0;i<res.size();++i) printf("=(%llu^2-1)*(%llu^2-1)", res[i].first, res[i].second);
            printf("\n");
        }
    }
    return 0;
}
