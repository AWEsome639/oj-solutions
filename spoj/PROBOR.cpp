#include <cstdio>
int main(){
    double p;
    int n;
    if(scanf("%lf %d",&p,&n)!=2) return 0;
    double q[31];
    for(int b=0;b<31;b++) q[b]=-1.0;
    for(int i=0;i<n;i++){
        long long a;
        if(scanf("%lld",&a)!=1) return 0;
        for(int b=0;b<31;b++){
            int bit=(int)((a>>b)&1);
            if(q[b]<0.0) q[b]= bit?0.0:1.0;
            else if(bit==0) q[b]= q[b] + (1.0-q[b])*p;
            else q[b]= q[b]*p;
        }
    }
    double ans=0.0;
    for(int b=0;b<31;b++) ans += (1.0-q[b])*(double)(1LL<<b);
    printf("%.2f\n", ans);
    return 0;
}
