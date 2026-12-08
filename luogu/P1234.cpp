#include <cstdio>
#include <vector>
#include <string>
using namespace std;
int main(){
    int n,m;
    if(scanf("%d %d",&n,&m)!=2)return 0;
    vector<string> g(n);
    char buf[1005];
    for(int i=0;i<n;i++){ if(scanf("%s",buf)!=1) return 0; g[i]=buf; }
    long long cnt=0;
    const char* pat="hehe";
    // 四个方向：右、左、下、上（"-hehe" 与 "hehe-" 都算，只要连续四格拼出 hehe）
    int dx[4]={0,0,1,-1}, dy[4]={1,-1,0,0};
    for(int i=0;i<n;i++)for(int j=0;j<m;j++){
        for(int d=0;d<4;d++){
            int x=i, y=j; bool ok=true;
            for(int k=0;k<4;k++){
                int nx=i+dx[d]*k, ny=j+dy[d]*k;
                if(nx<0||ny<0||nx>=n||ny>=m){ ok=false; break; }
                if(g[nx][ny]!=pat[k]){ ok=false; break; }
            }
            if(ok) cnt++;
        }
    }
    printf("%lld\n", cnt);
    return 0;
}
