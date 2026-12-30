#include <cstdio>
#include <vector>
int main(){
    int n,q; if(scanf("%d %d",&n,&q)!=2) return 0;
    std::vector<long long> a(n,0);
    for(int i=0;i<q;i++){
        int l,r; long long t;
        if(scanf("%d %d %lld",&l,&r,&t)!=3) return 0;
        for(int j=l-1;j<=r-1;j++) a[j]=t;
    }
    for(int i=0;i<n;i++) printf("%lld\n",a[i]);
    return 0;
}
