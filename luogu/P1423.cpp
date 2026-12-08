// P1423 小玉在游泳：第一步 2 米，之后每步是上一步的 98%，问达到 s 米需要多少步。
// 直接累加模拟（s<100，最多几百步）。用极小 epsilon 防止浮点尾差造成多算一步。
// 说明：s 最多 1 位小数，而第 n>=2 步的累计距离不是 1 位小数，故不存在「恰好相等」的边界歧义（n=1 时 s=2.0 也能正确处理）。
#include <cstdio>
int main(){
    double s;
    if(scanf("%lf",&s)!=1) return 0;
    if(s<=0){ printf("0\n"); return 0; }
    double sum=0.0, step=2.0;
    int n=0;
    while(sum < s-1e-9){ sum+=step; step*=0.98; n++; }
    printf("%d\n", n);
    return 0;
}
