#include <cstdio>
static unsigned char dist[1<<20];
static int q[1<<20];
int main(){
    int mask[20];
    for(int i=0;i<20;i++){
        int m=1<<i;
        if(i>0) m|=1<<(i-1);
        if(i<19) m|=1<<(i+1);
        mask[i]=m;
    }
    for(int i=0;i<(1<<20);i++) dist[i]=255;
    int h=0,t=0;
    dist[0]=0; q[t++]=0;
    while(h<t){
        int s=q[h++];
        unsigned char d=dist[s];
        for(int i=0;i<20;i++){
            int ns=s^mask[i];
            if(dist[ns]==255){ dist[ns]=d+1; q[t++]=ns; }
        }
    }
    int st=0,x;
    for(int i=0;i<20;i++){ if(scanf("%d",&x)!=1) return 0; if(x) st|=1<<i; }
    printf("%d\n", (int)dist[st]);
    return 0;
}
