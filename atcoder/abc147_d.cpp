#include <cstdio>
int main(){
    int n; scanf("%d",&n);
    long long cnt[61]={0};
    for(int i=0;i<n;i++){
        unsigned long long a; scanf("%llu",&a);
        for(int b=0;b<60;b++) if((a>>b)&1ULL) cnt[b]++;
    }
    long long MOD=1000000007, ans=0, p=1;
    for(int b=0;b<60;b++){
        long long ones=cnt[b], zeros=n-ones;
        long long pairs=(long long)((__int128)ones*zeros%MOD);
        ans=(ans+p%MOD*(pairs%MOD))%MOD;
        p=p*2%MOD;
    }
    printf("%lld\n", ans);
    return 0;
}
