#include <cstdio>
#include <vector>
int main(){
    int T; if(scanf("%d",&T)!=1) return 0;
    for(int tc=1; tc<=T; ++tc){
        int n; scanf("%d",&n);
        std::vector<int> a(n);
        int x = 0;
        for(int i=0;i<n;++i){ scanf("%d",&a[i]); x ^= a[i]; }
        long long cnt = 0;
        if(x != 0){
            for(int i=0;i<n;++i){
                int t = a[i] ^ x;
                if(t < a[i]) ++cnt;
            }
        }
        printf("Case %d: %lld\n", tc, cnt);
    }
    return 0;
}
