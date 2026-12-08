#include <cstdio>
#include <vector>
#include <cstdlib>
using namespace std;
int main(){
    int n,m; if(scanf("%d%d",&n,&m)!=2) return 0;
    vector<vector<int>> h(n, vector<int>(m));
    char buf[1005];
    for(int i=0;i<n;i++){
        scanf("%s",buf);
        for(int j=0;j<m;j++)h[i][j]=buf[j]-'0';
    }
    long long ans=0;
    int dx[4]={-1,1,0,0},dy[4]={0,0,-1,1};
    for(int i=0;i<n;i++)for(int j=0;j<m;j++){
        if(h[i][j]>0) ans+=2; // 顶+底
        for(int k=0;k<4;k++){
            int x=i+dx[k],y=j+dy[k];
            if(x<0||x>=n||y<0||y>=m) ans+=h[i][j];
            else ans+=max(0,h[i][j]-h[x][y]);
        }
    }
    printf("%lld\n",ans);
    return 0;
}
