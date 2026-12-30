#include <cstdio>
#include <cstdlib>
int main(){
    int T;
    if(scanf("%d",&T)!=1) return 0;
    while(T--){
        int M,N,sx,sy,ex,ey;
        char dirs[16];
        scanf("%d %d",&M,&N);
        scanf("%d %d",&sx,&sy);
        scanf("%d %d",&ex,&ey);
        scanf("%15s",dirs);
        long long total=0;
        bool ok=true;
        for(int t=0;t<2;t++){
            int best=-1;
            if(sx==ex&&sy==ey){ best=0; }
            else{
                for(int k=0;k<2;k++){
                    char c=dirs[2*t+k];
                    int qx=ex,qy=ey;
                    if(c=='L') qy=ey+1;
                    else if(c=='R') qy=ey-1;
                    else if(c=='U') qx=ex+1;
                    else qx=ex-1;
                    if(qx<0||qx>=M||qy<0||qy>=N) continue;
                    int d=abs(qx-sx)+abs(qy-sy)+1;
                    if(best<0||d<best) best=d;
                }
            }
            if(best<0){ ok=false; break; }
            total+=best;
        }
        printf("%lld\n", ok?total:-1LL);
    }
    return 0;
}
