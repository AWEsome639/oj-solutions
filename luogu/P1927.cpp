// P1927 防护伞：N 个点，选其中一个点作圆心，圆要覆盖所有点，使面积最小。
// 对每个点 i 求 max_j |PiPj|^2，取最小者 M，面积 = pi * M（半径平方就是 M，不必开方）。
// pi = 3.1415926535，输出保留 4 位小数。
#include <cstdio>
int main(){
    int n;
    if(scanf("%d",&n)!=1) return 0;
    static long long x[1005], y[1005];
    for(int i=0;i<n;i++) scanf("%lld %lld",&x[i],&y[i]);
    long long best=-1;
    for(int i=0;i<n;i++){
        long long mx=0;
        for(int j=0;j<n;j++){
            long long dx=x[i]-x[j], dy=y[i]-y[j];
            long long d2=dx*dx+dy*dy;
            if(d2>mx) mx=d2;
        }
        if(best<0 || mx<best) best=mx;
    }
    double pi=3.1415926535;
    printf("%.4f\n", pi*(double)best);
    return 0;
}
