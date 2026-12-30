#include <cstdio>
const int MAXQ=200005;
long long qv[MAXQ]; long long qc[MAXQ]; int head=0, tail=0;
int main(){
    int q; if(scanf("%d",&q)!=1) return 0;
    while(q--){
        int t; scanf("%d",&t);
        if(t==1){ long long x,c; scanf("%lld %lld",&x,&c); qv[tail]=x; qc[tail]=c; tail++; }
        else {
            long long c; scanf("%lld",&c);
            long long sum=0;
            while(c>0){
                long long take = qc[head] < c ? qc[head] : c;
                sum += take*qv[head];
                qc[head]-=take; c-=take;
                if(qc[head]==0) head++;
            }
            printf("%lld\n", sum);
        }
    }
    return 0;
}
