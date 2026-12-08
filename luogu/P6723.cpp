// P6723 [COCI 2015/2016 #5] ZAMKA
// 在 [L,D] 中找数字和为 X 的最小整数 N 与最大整数 M（保证存在）。
// 范围只有 1e4，直接从小到大扫一遍即可。
#include <cstdio>
static inline int dsum(int v){
    int s=0;
    while(v){ s+=v%10; v/=10; }
    return s;
}
int main(){
    int L,D,X;
    if(scanf("%d %d %d",&L,&D,&X)!=3) return 0;
    int mn=-1, mx=-1;
    for(int v=L;v<=D;v++){
        if(dsum(v)==X){
            if(mn<0) mn=v;
            mx=v;
        }
    }
    printf("%d\n%d\n", mn, mx);
    return 0;
}
