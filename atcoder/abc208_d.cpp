#include <cstdio>
#include <vector>
using namespace std;
int main(){
    int n,m; scanf("%d %d",&n,&m);
    const long long INF=1LL<<60;
    vector<vector<long long>> d(n+1, vector<long long>(n+1, INF));
    for(int i=1;i<=n;i++) d[i][i]=0;
    for(int i=0;i<m;i++){ int a,b; long long c; scanf("%d %d %lld",&a,&b,&c); if(c<d[a][b]) d[a][b]=c; }
    long long total=0;
    for(int k=1;k<=n;k++){
        for(int i=1;i<=n;i++) for(int j=1;j<=n;j++)
            if(d[i][k]+d[k][j] < d[i][j]) d[i][j]=d[i][k]+d[k][j];
        for(int i=1;i<=n;i++) for(int j=1;j<=n;j++) if(d[i][j]<INF) total+=d[i][j];
    }
    printf("%lld\n", total);
    return 0;
}
