#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;
int n,m,best=0;
vector<vector<char>> g;
// T-pentomino 四个旋转（5 格），坐标相对其自身
const int T[4][5][2]={
    {{0,0},{0,1},{0,2},{1,1},{2,1}},   // ### / .#. / .#.
    {{0,1},{1,0},{1,1},{1,2},{2,1}},   // ..# / ### / ..#
    {{0,1},{1,1},{2,0},{2,1},{2,2}},   // .#. / .#. / ###
    {{0,0},{1,0},{1,1},{1,2},{2,0}},   // #.. / ### / #..
};
void dfs(int freec,int placed){
    if(placed + freec/5 <= best) return;
    int r=-1,c=-1;
    for(int i=0;i<n&&r<0;i++)for(int j=0;j<m;j++) if(!g[i][j]){ r=i;c=j; break; }
    if(r<0){ best=max(best,placed); return; }
    for(int s=0;s<4;s++)for(int a=0;a<5;a++){
        // 让形状第 a 个格子落在 (r,c)
        int orr=r-T[s][a][0], occ=c-T[s][a][1];
        bool ok=true; int rr[5],cc[5];
        for(int k=0;k<5;k++){
            rr[k]=orr+T[s][k][0]; cc[k]=occ+T[s][k][1];
            if(rr[k]<0||rr[k]>=n||cc[k]<0||cc[k]>=m||g[rr[k]][cc[k]]){ ok=false; break; }
        }
        if(!ok) continue;
        for(int k=0;k<5;k++) g[rr[k]][cc[k]]=1;
        dfs(freec-5, placed+1);
        for(int k=0;k<5;k++) g[rr[k]][cc[k]]=0;
    }
    g[r][c]=1; dfs(freec-1, placed); g[r][c]=0;
}
int main(){
    scanf("%d %d",&n,&m); g.assign(n, vector<char>(m,0));
    dfs(n*m,0); printf("%d\n",best); return 0;
}
