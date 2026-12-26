#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){
    int T;
    if(scanf("%d",&T)!=1) return 0;
    while(T--){
        int P; long long M;
        scanf("%d %lld",&P,&M);
        vector<ll> a(P);
        for(int i=0;i<P;i++) scanf("%lld",&a[i]);
        int l=0; ll sum=0; int bestLen=0; ll bestSum=0;
        for(int r=0;r<P;r++){
            sum += a[r];
            while(l<=r && sum > M){ sum -= a[l]; l++; }
            if(l<=r){
                int len=r-l+1;
                if(len>bestLen || (len==bestLen && sum<bestSum)){
                    bestLen=len; bestSum=sum;
                }
            }
        }
        if(bestLen==0) printf("0 0\n");
        else printf("%lld %d\n", bestSum, bestLen);
    }
    return 0;
}
