#include <bits/stdc++.h>
using namespace std;
long long D[35][35], cost[3][35];
int main(){
    int n,c; if(scanf("%d %d",&n,&c)!=2) return 0;
    for(int i=1;i<=c;i++)for(int j=1;j<=c;j++) scanf("%lld",&D[i][j]);
    for(int i=0;i<3;i++)for(int k=0;k<=c;k++) cost[i][k]=0;
    for(int i=1;i<=n;i++)for(int j=1;j<=n;j++){
        int a;scanf("%d",&a);
        int k=(i+j)%3;
        for(int col=1;col<=c;col++) cost[k][col]+=D[a][col];
    }
    long long ans=1LL<<60;
    for(int x=1;x<=c;x++)for(int y=1;y<=c;y++)for(int z=1;z<=c;z++){
        if(x==y||y==z||x==z) continue;
        ans=min(ans,cost[0][x]+cost[1][y]+cost[2][z]);
    }
    printf("%lld\n",ans);
    return 0;
}
