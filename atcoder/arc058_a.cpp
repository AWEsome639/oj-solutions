#include <cstdio>
int main(){
    int n,k; scanf("%d %d",&n,&k);
    int bad[10]={0};
    for(int i=0;i<k;i++){ int d; scanf("%d",&d); bad[d]=1; }
    for(long long v=n; v<=10000000; v++){
        long long x=v; int ok=1;
        if(x==0) ok = !bad[0];
        while(x>0){ if(bad[x%10]){ ok=0; break; } x/=10; }
        if(ok){ printf("%lld\n", v); break; }
    }
    return 0;
}
