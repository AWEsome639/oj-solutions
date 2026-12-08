#include <cstdio>
int main(){
    int x,n;
    if(scanf("%d",&x)!=1)return 0;
    if(scanf("%d",&n)!=1)return 0;
    long long sum=0;
    for(int i=0;i<n;i++){ int p; if(scanf("%d",&p)!=1) return 0; sum+=p; }
    printf("%lld\n", (long long)(n+1)*x - sum);
    return 0;
}
