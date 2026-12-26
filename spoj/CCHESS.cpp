#include <bits/stdc++.h>
using namespace std;
static long long d[64][64];
static const long long INF=1e18;
int main(){
    for(int i=0;i<64;i++) for(int j=0;j<64;j++) d[i][j]=(i==j)?0:INF;
    int dx[8]={2,2,-2,-2,1,1,-1,-1};
    int dy[8]={1,-1,1,-1,2,-2,2,-2};
    for(int x=0;x<8;x++) for(int y=0;y<8;y++){
        int u=x*8+y;
        for(int k=0;k<8;k++){
            int nx=x+dx[k],ny=y+dy[k];
            if(nx>=0&&nx<8&&ny>=0&&ny<8){
                int v=nx*8+ny;
                long long w=1LL*x*nx+1LL*y*ny;
                if(w<d[u][v]) d[u][v]=w;
            }
        }
    }
    for(int k=0;k<64;k++) for(int i=0;i<64;i++) if(d[i][k]<INF) for(int j=0;j<64;j++){
        long long cand=d[i][k]+d[k][j];
        if(cand<d[i][j]) d[i][j]=cand;
    }
    int a,b,c,dd;
    while(scanf("%d %d %d %d",&a,&b,&c,&dd)==4){
        long long ans=d[a*8+b][c*8+dd];
        if(ans>=INF/2) printf("-1\n"); else printf("%lld\n",ans);
    }
    return 0;
}
