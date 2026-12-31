#include <cstdio>
#include <vector>
#include <algorithm>
int main(){
    int n; if(scanf("%d",&n)!=1) return 0;
    std::vector<std::vector<int>> pos(n+1);
    for(int i=1;i<=n;i++){ int a; scanf("%d",&a); if(a<=n) pos[a].push_back(i); }
    int q; scanf("%d",&q);
    for(int i=0;i<q;i++){
        int l,r,x; scanf("%d %d %d",&l,&r,&x);
        if(x>n){ printf("0\n"); continue; }
        const std::vector<int>& v = pos[x];
        long long c = std::upper_bound(v.begin(),v.end(),r) - std::lower_bound(v.begin(),v.end(),l);
        printf("%lld\n",c);
    }
    return 0;
}
