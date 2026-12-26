#include <bits/stdc++.h>
using namespace std;
int main(){
    int t;
    if(scanf("%d",&t)!=1) return 0;
    const int MOD=10007;
    while(t--){
        long long n; scanf("%lld",&n);
        long long base=(n+1)%MOD, exp=n-1, ans=1;
        while(exp>0){
            if(exp&1) ans=ans*base%MOD;
            base=base*base%MOD;
            exp>>=1;
        }
        printf("%lld\n", ans%MOD);
    }
    return 0;
}
