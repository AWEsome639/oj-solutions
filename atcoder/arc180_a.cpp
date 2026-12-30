#include <cstdio>
#include <cstring>
const long long MOD = 1000000007LL;
int main(){
    int n; char s[250005];
    if (scanf("%d %s",&n,s)!=2) return 0;
    long long ans=1; int i=0;
    while(i<n){
        int j=i;
        while(j+1<n && s[j+1]!=s[j]) j++;
        long long L=j-i+1;
        ans = ans % MOD * (((L+1)/2)%MOD) % MOD;
        i=j+1;
    }
    printf("%lld\n", ans%MOD);
    return 0;
}
