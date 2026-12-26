#include <bits/stdc++.h>
using namespace std;
char g[25][25];
int vis[25][25];
int main(){
    int R,C,cr,cc;
    while(scanf("%d%d%d%d",&R,&C,&cr,&cc)==4){
        if(R==0&&C==0&&cr==0&&cc==0) break;
        for(int i=0;i<R;i++) scanf("%s",g[i]);
        memset(vis,0,sizeof(vis));
        int qx[500],qy[500],h=0,t=0;
        int sx=cr-1,sy=cc-1;
        vis[sx][sy]=1; qx[t]=sx; qy[t]=sy; t++;
        int per=0;
        while(h<t){
            int x=qx[h],y=qy[h]; h++;
            static const int dx4[4]={1,-1,0,0}, dy4[4]={0,0,1,-1};
            for(int d=0;d<4;d++){
                int nx=x+dx4[d],ny=y+dy4[d];
                if(nx<0||nx>=R||ny<0||ny>=C||g[nx][ny]=='.') per++;
            }
            for(int dx=-1;dx<=1;dx++)
                for(int dy=-1;dy<=1;dy++){
                    if(dx==0&&dy==0) continue;
                    int nx=x+dx,ny=y+dy;
                    if(nx>=0&&nx<R&&ny>=0&&ny<C&&g[nx][ny]=='X'&&!vis[nx][ny]){
                        vis[nx][ny]=1; qx[t]=nx; qy[t]=ny; t++;
                    }
                }
        }
        printf("%d\n",per);
    }
    return 0;
}
