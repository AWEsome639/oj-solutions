#include <cstdio>
#include <cstring>

static int mx[15], my[15];
static int mv[400][3];
static int nmv=0;
static unsigned char win[1<<15];
static int ind[16][16];

int main(){
    int id=0;
    for(int r=0;r<5;r++)
        for(int c=0;c<=r;c++){
            mx[id]=2*c+(4-r);
            my[id]=r;
            id++;
        }
    if(id!=15) return 1;
    for(int i=0;i<12;i++) for(int j=0;j<12;j++) ind[i][j]=-1;
    for(int i=0;i<15;i++) ind[mx[i]][my[i]]=i;
    int dx[6]={2,-2,1,-1,1,-1}, dy[6]={0,0,1,-1,-1,1};
    for(int p=0;p<15;p++){
        for(int d=0;d<6;d++){
            int ax=mx[p]+dx[d], ay=my[p]+dy[d];
            int bx=mx[p]+2*dx[d], by=my[p]+2*dy[d];
            if(ax<0||ax>12||ay<0||ay>12) continue;
            if(bx<0||bx>12||by<0||by>12) continue;
            int m1=ind[ax][ay], m2=ind[bx][by];
            if(m1<0||m2<0) continue;
            mv[nmv][0]=p; mv[nmv][1]=m1; mv[nmv][2]=m2; nmv++;
        }
    }
    memset(win,0,sizeof(win));
    for(int m=0;m<(1<<15);m++){
        if(__builtin_popcount((unsigned)m)==1) win[m]=1;
    }
    for(int pc=2;pc<=15;pc++){
        for(int m=0;m<(1<<15);m++){
            if(__builtin_popcount((unsigned)m)!=pc) continue;
            int ok=0;
            for(int k=0;k<nmv&&!ok;k++){
                int a=mv[k][0], b=mv[k][1], c=mv[k][2];
                if(((m>>a)&1)&&((m>>b)&1)&&!((m>>c)&1)){
                    int nm=m & ~(1<<a) & ~(1<<b);
                    nm |= (1<<c);
                    if(win[nm]) ok=1;
                }
            }
            if(ok) win[m]=1;
        }
    }
    int N;
    while(scanf("%d",&N)==1){
        if(N<=0) break;
        int m=0;
        for(int i=0;i<N;i++){
            int p;
            if(scanf("%d",&p)!=1) break;
            if(p>=1&&p<=15) m|=(1<<(p-1));
        }
        printf("%s\n", win[m]?"yes":"no");
    }
    return 0;
}
