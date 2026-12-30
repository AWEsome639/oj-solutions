#include <cstdio>
int main(){
    long long m,n,N; if(scanf("%lld %lld %lld",&m,&n,&N)!=3) return 0;
    long long total=N, cur=N;
    while(cur>=m){
        long long k=cur/m;
        total += k*n;
        cur = cur%m + k*n;
    }
    printf("%lld\n", total);
    return 0;
}
