// P14643 [POI 2025/2026 #1] 托运 / Carry-on luggage
// 行李箱 (X,Y,Z) 要能装进每条航线的箱子（每条航线可独立旋转）。
// 单条航线：把行李箱三边排序 x<=y<=z、该航线的三边排序 a<=b<=c，则"能装进"当且仅当 x<=a, y<=b, z<=c
//   （排序对排序是最优匹配，必要性由 Hall 条件/交换论证可得）。
// 于是答案 = (min a_i) * (min b_i) * (min c_i)，每条航线先把三边升序排列。
// 注意：min a <= min b <= min c 自动成立（由 a_i<=b_i<=c_i）。
#include <cstdio>
#include <algorithm>
using namespace std;
int main(){
    int n;
    if(scanf("%d",&n)!=1) return 0;
    long long A=(long long)4e18, B=(long long)4e18, C=(long long)4e18;
    for(int i=0;i<n;i++){
        long long t[3];
        scanf("%lld %lld %lld",&t[0],&t[1],&t[2]);
        sort(t,t+3);
        if(t[0]<A) A=t[0];
        if(t[1]<B) B=t[1];
        if(t[2]<C) C=t[2];
    }
    printf("%lld\n", A*B*C);
    return 0;
}
