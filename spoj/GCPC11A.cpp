#include <cstdio>
#include <vector>
using namespace std;
typedef unsigned long long ull;
typedef __int128 lll;
int main(){
    int t; if(scanf("%d",&t)!=1) return 0;
    while(t--){
        ull n,k; scanf("%llu %llu",&n,&k);
        ull x=k; lll best=-1;
        for(ull p=2;p*p<=x;p++){
            if(x%p) continue;
            int a=0; while(x%p==0){ x/=p; a++; }
            lll e=0; ull pw=p;
            while(pw<=n){
                e += (lll)(n/pw);
                if(pw > n/p) break;
                pw*=p;
            }
            lll cand = e/a;
            if(best<0 || cand<best) best=cand;
        }
        if(x>1){ ull p=x; int a=1; lll e=0; ull pw=p;
            while(pw<=n){ e += (lll)(n/pw); if(pw>n/p) break; pw*=p; }
            lll cand=e/a; if(best<0||cand<best) best=cand;
        }
        long long out=(long long)best; printf("%lld\n",out);
    }
    return 0;
}
