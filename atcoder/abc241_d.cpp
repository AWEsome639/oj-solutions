#include <cstdio>
#include <set>
using namespace std;
int main(){
    int q; scanf("%d",&q);
    multiset<long long> s;
    while(q--){
        int c; long long x; int k;
        scanf("%d %lld",&c,&x);
        if(c==1){ s.insert(x); continue; }
        scanf("%d",&k);
        if(c==2){
            auto it=s.upper_bound(x);
            if(it==s.begin()){ printf("-1\n"); continue; }
            --it; bool ok=true;
            for(int i=1;i<k;i++){ if(it==s.begin()){ ok=false; break; } --it; }
            printf("%lld\n", ok? *it : -1LL);
        } else {
            auto it=s.lower_bound(x);
            if(it==s.end()){ printf("-1\n"); continue; }
            bool ok=true;
            for(int i=1;i<k;i++){ ++it; if(it==s.end()){ ok=false; break; } }
            printf("%lld\n", ok? *it : -1LL);
        }
    }
    return 0;
}
