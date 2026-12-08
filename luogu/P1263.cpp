#include <cstdio>
#include <vector>
#include <cstring>
using namespace std;
int m,n;
vector<vector<int>> a;
vector<vector<int>> rowId, colId;
vector<vector<int>> adj;
vector<int> matchL, matchR;
vector<char> used;
int R,C;
bool dfs(int u){
    for(int v:adj[u]){
        if(used[v])continue;
        used[v]=1;
        if(matchR[v]<0 || dfs(matchR[v])){ matchR[v]=u; matchL[u]=v; return true; }
    }
    return false;
}
int main(){
    if(scanf("%d %d",&m,&n)!=2)return 0;
    a.assign(m, vector<int>(n));
    for(int i=0;i<m;i++)for(int j=0;j<n;j++){ if(scanf("%d",&a[i][j])!=1) return 0; }
    // 行段编号：每行被「墙」切成若干段
    rowId.assign(m, vector<int>(n,-1));
    colId.assign(m, vector<int>(n,-1));
    R=0;
    for(int i=0;i<m;i++){
        bool in=false;
        for(int j=0;j<n;j++){
            if(a[i][j]==2){ in=false; continue; }
            if(!in){ in=true; R++; }
            rowId[i][j]=R-1;
        }
    }
    C=0;
    for(int j=0;j<n;j++){
        bool in=false;
        for(int i=0;i<m;i++){
            if(a[i][j]==2){ in=false; continue; }
            if(!in){ in=true; C++; }
            colId[i][j]=C-1;
        }
    }
    adj.assign(R, {});
    for(int i=0;i<m;i++)for(int j=0;j<n;j++){
        if(a[i][j]==0) adj[rowId[i][j]].push_back(colId[i][j]);
    }
    matchL.assign(R,-1); matchR.assign(C,-1);
    int ans=0;
    for(int u=0;u<R;u++){
        used.assign(C,0);
        if(dfs(u)) ans++;
    }
    printf("%d\n", ans);
    // 输出方案：每条匹配边对应一个空地格
    for(int i=0;i<m;i++)for(int j=0;j<n;j++){
        if(a[i][j]==0 && rowId[i][j]>=0 && matchL[rowId[i][j]]==colId[i][j]){
            // 需保证这条匹配确实被选中且该格是代表点
            printf("%d %d\n", i+1, j+1);
            matchL[rowId[i][j]]=-2;   // 防止同一行段重复输出
        }
    }
    return 0;
}
