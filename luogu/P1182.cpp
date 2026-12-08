// P1182 数列分段 Section II：把 N 个数分成 M 段（连续、非空），使各段和的最大值最小。
// 经典二分答案：check(x) 用贪心判断能否在「每段和 <= x」前提下分出不大于 M 段。
// 注意 A_i 可以为 0（非负整数），故下界取 max(A_i)、上界取总和。
#include <cstdio>
static int n,m;
static long long a[100005];
static bool check(long long x){
    long long cur=0;
    int seg=1;
    for(int i=0;i<n;i++){
        if(cur + a[i] <= x) cur += a[i];
        else { seg++; cur = a[i]; }
        if(seg > m) return false;
    }
    return true;
}
int main(){
    if(scanf("%d %d",&n,&m)!=2) return 0;
    long long sum=0, mx=0;
    for(int i=0;i<n;i++){
        scanf("%lld",&a[i]);
        sum+=a[i];
        if(a[i]>mx) mx=a[i];
    }
    long long lo=mx, hi=sum;      // 答案必在 [max, sum]
    while(lo<hi){
        long long mid = lo + (hi-lo)/2;
        if(check(mid)) hi=mid; else lo=mid+1;
    }
    printf("%lld\n", lo);
    return 0;
}
