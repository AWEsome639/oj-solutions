#include <bits/stdc++.h>
using namespace std;
int main(){
    int t;
    if(scanf("%d",&t)!=1) return 0;
    while(t--){
        long long n; scanf("%lld",&n);
        long double comb=1.0L;
        for(int i=1;i<=8;i++) comb *= (long double)(n+i)/(long double)i;
        long double ans=(long double)(n+9)/9.0L - 1.0L/comb;
        printf("%.6Lf\n",ans);
    }
    return 0;
}
