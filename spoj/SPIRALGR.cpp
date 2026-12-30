#include <cstdio>
#include <cstring>
#include <queue>
using namespace std;
const int MAXN=46000;
const int GS=215;
const int C=107;
static int gx[MAXN+1], gy[MAXN+1];
static int cell[GS][GS];
static char visited[GS][GS];
static int distv[GS][GS];
static bool comp[MAXN+1];
void sieve(){
    for(int i=2;i<=MAXN;i++){
        if(!comp[i]) for(long long j=(long long)i*i;j<=MAXN;j+=i) comp[j]=true;
    }
}
int main(){
    sieve();
    gx[1]=0; gy[1]=0;
    int x=0,y=0,val=1;
    int dl[4]={1,0,-1,0}, dy2[4]={0,1,0,-1};
    int dir=0, len=1;
    while(val<MAXN){
        for(int rep=0;rep<2;rep++){
            for(int s=0;s<len;s++){
                x+=dl[dir]; y+=dy2[dir]; val++;
                if(val<=MAXN){ gx[val]=x; gy[val]=y; }
            }
            dir=(dir+1)%4;
            if(val>=MAXN) break;
        }
        len++;
        if(val>=MAXN) break;
    }
    for(int i=0;i<GS;i++) for(int j=0;j<GS;j++) cell[i][j]=-1;
    for(int v=1;v<=MAXN;v++){
        int cx=gx[v]+C, cy=gy[v]+C;
        if(cx>=0&&cx<GS&&cy>=0&&cy<GS) cell[cx][cy]=v;
    }
    int a,b; int tc=0;
    static int qx[GS*GS], qy[GS*GS];
    while(scanf("%d %d",&a,&b)==2){
        tc++;
        int sx=gx[a]+C, sy=gy[a]+C, tx=gx[b]+C, ty=gy[b]+C;
        int ans=-1;
        memset(visited,0,sizeof(visited));
        int hd=0, tl=0; qx[tl]=sx; qy[tl]=sy; tl++; visited[sx][sy]=1; distv[sx][sy]=0;
        while(hd<tl){
            int cx=qx[hd]; int cy=qy[hd]; hd++;
            if(cx==tx&&cy==ty){ ans=distv[cx][cy]; break; }
            for(int d=0;d<4;d++){
                int nx=cx+dl[d], ny=cy+dy2[d];
                if(nx<0||ny<0||nx>=GS||ny>=GS) continue;
                if(visited[nx][ny]) continue;
                int v=cell[nx][ny];
                if(v<1) continue;
                if(v!=1 && !comp[v]) continue;
                visited[nx][ny]=1; distv[nx][ny]=distv[cx][cy]+1;
                qx[tl]=nx; qy[tl]=ny; tl++;
            }
        }
        if(ans<0) printf("Case %d: impossible\n",tc);
        else printf("Case %d: %d\n",tc,ans);
    }
    return 0;
}
