#include <bits/stdc++.h>
using namespace std;
static bool adj[120][120];
static int matchR[120];
static bool seen[120];
bool dfs(int r){
    for(int c=0;c<120;c++){
        if(!adj[r][c] || seen[c]) continue;
        seen[c]=true;
        if(matchR[c]==-1 || dfs(matchR[c])){
            matchR[c]=r;
            return true;
        }
    }
    return false;
}
int main(){
    int T;
    if(scanf("%d",&T)!=1) return 0;
    while(T--){
        int n; scanf("%d",&n);
        memset(adj,0,sizeof(adj));
        for(int i=0;i<n;i++){
            int x,y; scanf("%d %d",&x,&y);
            if(x>=0&&x<120&&y>=0&&y<120) adj[x][y]=true;
        }
        memset(matchR,-1,sizeof(matchR));
        int ans=0;
        for(int r=0;r<120;r++){
            memset(seen,0,sizeof(seen));
            if(dfs(r)) ans++;
        }
        printf("%d\n",ans);
    }
    return 0;
}
