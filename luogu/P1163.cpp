// P1163 银行贷款：贷款 w0，每月等额还款 w，共 m 个月，求月利率（百分数，四舍五入到 0.1%）。
// 设月利率为 r，还清条件等价于 w0 = w * (1 - (1+r)^(-m)) / r （两边同除以 (1+r)^m，避免溢出）。
// 上式右端关于 r 单调递减，故二分 r（答案 <= 300% ⇒ r ∈ [0,3]）。
#include <cstdio>
#include <cmath>
int main(){
    double w0,w; int m;
    if(scanf("%lf %lf %d",&w0,&w,&m)!=3) return 0;
    auto g=[&](double r)->double{          // g(r) = w0 - 还款现值，g(r)=0 即答案
        if(r < 1e-14) return w0 - w*(double)m;
        return w0 - w*(1.0-pow(1.0+r, -(double)m))/r;
    };
    double lo=0.0, hi=3.0;
    if(g(0.0) >= 0.0){ printf("0.0\n"); return 0; }   // 零利率即可还清
    for(int it=0; it<200; it++){
        double mid=(lo+hi)/2;
        if(g(mid) < 0) lo=mid; else hi=mid;
    }
    double pct=(lo+hi)/2*100.0;
    // 四舍五入到 0.1（正数，用 floor(x*10+0.5) 避免 %.1f 的银行家舍入）
    double rounded=floor(pct*10.0+0.5)/10.0;
    printf("%.1f\n", rounded);
    return 0;
}
