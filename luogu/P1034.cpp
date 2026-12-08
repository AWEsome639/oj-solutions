// P1034 [NOIP2002 提高组] 矩形覆盖
// n<=50 个点，用至多 k(<=4) 个边平行坐标轴、彼此完全分离（边与顶点都不许重合）的矩形覆盖所有点，最小化面积和。
// 做法：把点按 (x,y) 排序，DFS 逐点分配——放进已有的某个矩形（矩形会长大，需与其它矩形保持严格分离）
//       或新开一个矩形（点数不超过 k）。用当前面积和 >= 已知最优 剪枝。
#include <cstdio>
#include <algorithm>
using namespace std;
struct P{int x,y;};
static P p[55];
static int n,k;
static int ans;
struct Box{int x1,y1,x2,y2;bool used;};
static Box bx[4];
static inline int areaOf(const Box&b){ return b.used? (b.x2-b.x1)*(b.y2-b.y1) : 0; }
static inline bool separate(const Box&a,const Box&b){
    if(!a.used||!b.used) return true;
    if(a.x2 < b.x1 || b.x2 < a.x1) return true;   // x 轴严格分离
    if(a.y2 < b.y1 || b.y2 < a.y1) return true;   // y 轴严格分离
    return false;
}
static void dfs(int idx,int used,int sum){
    if(sum>=ans) return;
    if(idx==n){ ans=sum; return; }
    int x=p[idx].x, y=p[idx].y;
    for(int r=0;r<used;r++){
        Box old=bx[r], nb=old;
        if(x<nb.x1)nb.x1=x; if(x>nb.x2)nb.x2=x;
        if(y<nb.y1)nb.y1=y; if(y>nb.y2)nb.y2=y;
        int oa=areaOf(old), na=areaOf(nb);
        if(sum-oa+na>=ans) continue;
        bool ok=true;
        for(int s=0;s<used;s++) if(s!=r && !separate(nb,bx[s])){ ok=false; break; }
        if(!ok) continue;
        bx[r]=nb;
        dfs(idx+1, used, sum-oa+na);
        bx[r]=old;
    }
    if(used<k){
        Box nb{x,y,x,y,true};
        bool ok=true;
        for(int s=0;s<used;s++) if(!separate(nb,bx[s])){ ok=false; break; }
        if(ok){
            bx[used]=nb;
            dfs(idx+1, used+1, sum);
            bx[used]=Box{0,0,0,0,false};
        }
    }
}
int main(){
    if(scanf("%d %d",&n,&k)!=2) return 0;
    for(int i=0;i<n;i++) scanf("%d %d",&p[i].x,&p[i].y);
    sort(p,p+n,[](const P&a,const P&b){ return a.x!=b.x? a.x<b.x : a.y<b.y; });
    // 初始上界：整体一个大矩形的面积（k 个矩形只会更小）
    int mnx=1000,mxx=-1,mny=1000,mxy=-1;
    for(int i=0;i<n;i++){ mnx=min(mnx,p[i].x); mxx=max(mxx,p[i].x); mny=min(mny,p[i].y); mxy=max(mxy,p[i].y); }
    ans=(mxx-mnx)*(mxy-mny)+1;
    dfs(0,0,0);
    printf("%d\n", ans);
    return 0;
}
