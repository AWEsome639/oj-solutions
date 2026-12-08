// P1258 小车问题
// 两人同时到 B、车每次带一人。最优策略是让车不断往返接力（无限多次接力的极限）：
// 设全程用时 T，车始终在跑，净位移 s = b*(前进时间 - 后退时间)，
// 且每人在车上的时间为 前进时间的一半，代入「每人位移 = s」可解得
//   T = s*(3b + a) / (b*(b + 3a))
// 若车速不比人快（b <= a），最佳就是步行 T = s/a。
#include <cstdio>
int main(){
    double s,a,b;
    if(scanf("%lf %lf %lf",&s,&a,&b)!=3) return 0;
    double T;
    if(b <= a){
        T = (a > 0)? s/a : 0.0;
    } else {
        T = s*(3.0*b + a)/(b*(b + 3.0*a));
    }
    printf("%.6f\n", T);
    return 0;
}
