// P1457 [IOI1994/USACO2.1] 城堡 The Castle
// 位含义：1=西墙 2=北墙 4=东墙 8=南墙。先 flood fill 求房间数与各房间大小；
// 再枚举每格的北墙(r>1)与东墙(c<m)，拆掉后新房间 = 两房间大小之和；
// 取新房间最大者，平局按「最靠西(c 最小) → 最靠南(r 最大) → 同格 N 优先于 E」。
// 输出格式：北墙写作 (r, c, N)（南邻单位的北墙），东墙写作 (r, c, E)（西邻单位的东墙）。
#include <cstdio>
static int n,m;
static int g[55][55];
static int id[55][55];
static int sz[3000];
static int cntRooms=1;
int main(){
    if(scanf("%d %d",&m,&n)!=2) return 0;
    for(int r=1;r<=n;r++) for(int c=1;c<=m;c++) scanf("%d",&g[r][c]);
    // flood fill
    static int st[3000][2];
    for(int r=1;r<=n;r++) for(int c=1;c<=m;c++){
        if(id[r][c]) continue;
        int cur=cntRooms++;
        int top=0; st[top][0]=r; st[top][1]=c; top++;
        id[r][c]=cur; int s=0;
        while(top){
            top--;
            int x=st[top][0], y=st[top][1];
            s++;
            if(!(g[x][y]&1) && y>1 && !id[x][y-1]){ id[x][y-1]=cur; st[top][0]=x; st[top][1]=y-1; top++; }
            if(!(g[x][y]&2) && x>1 && !id[x-1][y]){ id[x-1][y]=cur; st[top][0]=x-1; st[top][1]=y; top++; }
            if(!(g[x][y]&4) && y<m && !id[x][y+1]){ id[x][y+1]=cur; st[top][0]=x; st[top][1]=y+1; top++; }
            if(!(g[x][y]&8) && x<n && !id[x+1][y]){ id[x+1][y]=cur; st[top][0]=x+1; st[top][1]=y; top++; }
        }
        sz[cur]=s;
    }
    int rooms=cntRooms-1;
    int mx=0; for(int i=1;i<=rooms;i++) if(sz[i]>mx) mx=sz[i];
    // 枚举拆墙
    int best=-1, br=-1, bc=-1; char bd='?';
    for(int r=1;r<=n;r++) for(int c=1;c<=m;c++){
        // 北墙：与 (r-1,c) 之间
        if((g[r][c]&2) && r>1 && id[r][c]!=id[r-1][c]){
            int nv=sz[id[r][c]]+sz[id[r-1][c]];
            bool better = (nv>best) ||
                (nv==best && bc!=-1 && c<bc) ||
                (nv==best && c==bc && r>br) ||
                (nv==best && c==bc && r==br && bd=='E');
            if(better){ best=nv; br=r; bc=c; bd='N'; }
        }
        // 东墙：与 (r,c+1) 之间
        if((g[r][c]&4) && c<m && id[r][c]!=id[r][c+1]){
            int nv=sz[id[r][c]]+sz[id[r][c+1]];
            bool better = (nv>best) ||
                (nv==best && bc!=-1 && c<bc) ||
                (nv==best && c==bc && r>br);
            if(better){ best=nv; br=r; bc=c; bd='E'; }
        }
    }
    printf("%d\n%d\n%d\n%d %d %c\n", rooms, mx, best, br, bc, bd);
    return 0;
}
