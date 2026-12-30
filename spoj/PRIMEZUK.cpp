#include <cstdio>
using namespace std;
int main(){
    int T; if(scanf("%d",&T)!=1) return 0;
    for(int cs=1;cs<=T;cs++){
        int n; scanf("%d",&n);
        long long prod=1;
        for(int i=0;i<n;i++){ long long x; scanf("%lld",&x); prod*=x; }
        long long m=prod+1;
        long long best=1, rem=m;
        for(long long d=2; d*d<=rem; d++){
            while(rem%d==0){ rem/=d; best=d; }
        }
        if(rem>1) best=rem;
        printf("Case #%d: %lld\n", cs, best);
    }
    return 0;
}
