#include <cstdio>
int main(){
    long long n;
    while(scanf("%lld",&n)==1){
        if(n==0) break;
        long long need = 12*n;
        long long rmax = 1;
        while(4*(rmax+1)*(rmax+1) <= need) rmax++;
        long long ans = -1;
        for(long long r=rmax; r>=1; r--){
            if(need % r) continue;
            long long a = need/r - 4*r + 4;
            if(a >= 4 && a % 4 == 0){ ans = a + 8*(r-1); break; }
        }
        if(ans < 0) ans = need;
        printf("%lld\n", ans);
    }
    return 0;
}
