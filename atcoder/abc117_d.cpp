#include <bits/stdc++.h>
using namespace std;
int main(){
    int n; long long K;
    if(scanf("%d %lld",&n,&K)!=2) return 0;
    vector<long long> a(n);
    for(int i=0;i<n;i++) scanf("%lld",&a[i]);
    vector<long long> eq(62,-1), less_(62,-1);
    /* process bits from high to low */
    long long dpEq=0, dpLess=-1;
    for(int b=60;b>=0;b--){
        long long c1=0; for(long long x: a) if(x>>b&1) c1++;
        long long c0=n-c1;
        long long w=1LL<<b;
        long long nEq=-1, nLess=-1;
        if(dpLess>=0) nLess=dpLess+max(c1,c0)*w;
        if(dpEq>=0){
            if(K>>b&1){
                /* x bit 0 -> becomes less, XOR bit set for those with a bit 1 */
                nLess=max(nLess, dpEq+c1*w);
                nEq=max(nEq, dpEq+c0*w);
            } else {
                nEq=max(nEq, dpEq+c1*w);
            }
        }
        dpEq=nEq; dpLess=nLess;
    }
    printf("%lld\n", max(dpEq,dpLess));
    return 0;
}
