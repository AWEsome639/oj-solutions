#include <cstdio>
#include <cmath>
int main(){
    long long n; scanf("%lld",&n);
    long long sum=0;
    for(long long d=1; d*d<=n; d++){
        if(n%d==0){
            long long e=n/d;
            if(d!=n) sum+=d;
            if(e!=d && e!=n) sum+=e;
        }
    }
    if(n==1) sum=0;
    if(sum==n) printf("Perfect\n");
    else if(sum<n) printf("Deficient\n");
    else printf("Abundant\n");
    return 0;
}
