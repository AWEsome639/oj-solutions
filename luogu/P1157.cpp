// P1157 组合的输出：输出 1..n 中取 r 个数的所有组合（字典序、组内升序），每个数占 3 个场宽。
#include <cstdio>
static int n,r;
static int pick[32];
static void dfs(int depth,int start){
    if(depth==r){
        for(int i=0;i<r;i++) printf("%3d", pick[i]);
        printf("\n");
        return;
    }
    for(int v=start; v<=n; v++){
        if(n-v+1 < r-depth) break;      // 剩余数字不够，剪枝
        pick[depth]=v;
        dfs(depth+1, v+1);
    }
}
int main(){
    if(scanf("%d %d",&n,&r)!=2) return 0;
    if(r<0 || r>n) return 0;
    dfs(0,1);
    return 0;
}
