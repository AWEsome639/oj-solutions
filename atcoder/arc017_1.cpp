#include <cstdio>
int main(){
    long long n; if(scanf("%lld",&n)!=1) return 0;
    if(n<2){ printf("NO\n"); return 0; }
    bool ok=true;
    for(long long i=2;i*i<=n;i++) if(n%i==0){ ok=false; break; }
    printf("%s\n", ok?"YES":"NO");
    return 0;
}
