// P1232 [NOI2013] 树的计数
// 给定 DFS 序与 BFS 序，求所有符合条件的有根树的高度平均值（保留 3 位小数）。
// 做法（O(n)）：
//   A[v]=v 在 DFS 序中的位置，B[v]=v 在 BFS 序中的位置；
//   a[i] = DFS 序第 i 个点在 BFS 序中的位置；b[i] = BFS 序第 i 个点在 DFS 序中的位置。
//   · BFS 相邻 b[i] > b[i+1]  ⇒ 这两点必须不同层（强制分层）
//   · DFS 相邻 a[i]+1 < a[i+1] ⇒ 该区间内的点必须同层（强制不分层，用差分区间标记）
//   · 其余位置可自由选择是否在此分层（各 1/2 概率）⇒ 对答案贡献 0.5
//   答案用「两倍期望高度」的整数维护：强制分层 +2、自由位置 +1，最后除以 2。
#include <cstdio>
#include <cstring>
static int n;
static int a[200005], b[200005], A[200005], B[200005], s[200005];
int main(){
    if(scanf("%d",&n)!=1) return 0;
    for(int i=1;i<=n;i++){ scanf("%d",&a[i]); A[a[i]]=i; }
    for(int i=1;i<=n;i++){ scanf("%d",&b[i]); B[b[i]]=i; }
    for(int i=1;i<=n;i++){ a[i]=B[a[i]]; b[i]=A[b[i]]; }
    long long ans=4;              // 两倍期望：初始对应高度 2（根层+??），与参考做法一致
    s[1]=1; s[2]=-1;              // 根所在层
    for(int i=1;i<n;i++) if(a[i]+1 < a[i+1]){ s[a[i]]++; s[a[i+1]]--; }   // 强制同层
    for(int i=1;i<n;i++) if(b[i] > b[i+1]){ s[i]++; s[i+1]--; ans+=2; }   // 强制分层
    for(int i=1,k=0;i<n;i++){
        k += s[i];
        if(k==0) ans += 1;        // 自由位置，贡献 0.5（两倍下为 1）
    }
    printf("%.3f\n", ans/2.0);
    return 0;
}
