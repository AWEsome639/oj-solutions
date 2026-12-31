#include <bits/stdc++.h>
using namespace std;
int main(){
    int T;
    if(scanf("%d",&T)!=1) return 0;
    while(T--){
        long long T1,T2,T3;
        scanf("%lld %lld %lld",&T1,&T2,&T3);
        long long D=T1/T3;                 /* days per year */
        int Q; scanf("%d",&Q);
        while(Q--){
            long long Y,M;
            scanf("%lld %lld",&Y,&M);
            long long y=Y-1;               /* 0-based year index */
            long long lo=(y*T1+T2-1)/T2;   /* first full moon index m with day>=y*D */
            long long hi=((y+1)*T1-1)/T2;  /* last full moon index m with day<(y+1)*D */
            long long ans=0;
            if(lo>hi){
                ans=(M==0)?D:0;            /* whole year is one month, numbered 0 */
            }else{
                long long k=hi-lo+1;
                if(M>k) ans=0;
                else if(M==0){
                    long long f1=lo*T2/T3;
                    ans=f1-y*D;
                }else if(M<k){
                    long long f=(lo+M-1)*T2/T3;
                    long long g=(lo+M)*T2/T3;
                    ans=g-f;
                }else{
                    long long f=(lo+k-1)*T2/T3;
                    ans=(y+1)*D-f;
                }
            }
            printf("%lld\n",ans);
        }
    }
    return 0;
}
