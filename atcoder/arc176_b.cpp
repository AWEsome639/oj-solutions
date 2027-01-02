#include <bits/stdc++.h>
using namespace std;
static int dig(unsigned long long x){ // x>=1
    static int d[4]={6,2,4,8};
    return d[x&3ULL];
}
int main(){
    int T; if(scanf("%d",&T)!=1) return 0;
    while(T--){
        unsigned long long N,M,K;
        scanf("%llu %llu %llu",&N,&M,&K);
        int ans;
        if(N>=K){
            unsigned long long q=M-K;
            if(q==1ULL) ans=0;
            else {
                unsigned long long e=(N-K)%q;
                unsigned long long ex=K+e;
                ans=dig(ex);
            }
        } else {
            ans=dig(N);
        }
        printf("%d\n",ans);
    }
    return 0;
}
