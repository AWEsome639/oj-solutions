#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;
int main(){
    int n; if(scanf("%d",&n)!=1) return 0;
    vector<vector<int>> d(n, vector<int>(n));
    for(int i=0;i<n;i++)for(int j=0;j<n;j++)scanf("%d",&d[i][j]);
    int S=1<<n;
    const int INF=1e9;
    vector<int> dp((size_t)S*n, INF);
    dp[(1<<0)*n+0]=0;
    for(int mask=1;mask<S;mask++){
        for(int i=0;i<n;i++) if(mask>>i&1){
            int cur=dp[(size_t)mask*n+i];
            if(cur==INF) continue;
            for(int j=0;j<n;j++) if(!(mask>>j&1)){
                int &nx=dp[(size_t)(mask|(1<<j))*n+j];
                if(nx>cur+d[i][j]) nx=cur+d[i][j];
            }
        }
    }
    int ans=INF;
    for(int i=0;i<n;i++) ans=min(ans, dp[(size_t)(S-1)*n+i]+d[i][0]);
    printf("%d\n",ans);
    return 0;
}
