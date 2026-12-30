#include <cstdio>
#include <cstring>
#include <cstdlib>

static int f[105];
static int cu[1005], cv[1005], cfirst[1005], ctt[1005], cfreq[1005];
static char buf[256];

int main(){
    int S,C,R;
    int first=1;
    const int DEAD=8*60+15;
    while(scanf("%d %d %d",&S,&C,&R)==3){
        if(S==0&&C==0&&R==0) break;
        for(int i=0;i<C;i++){
            int u,v,tt,fq,hh,mm;
            scanf("%d %d", &u, &v);
            scanf("%s", buf);
            hh=(buf[0]-'0')*10+(buf[1]-'0');
            mm=(buf[3]-'0')*10+(buf[4]-'0');
            scanf("%d %d",&tt,&fq);
            cu[i]=u; cv[i]=v; cfirst[i]=hh*60+mm; ctt[i]=tt; cfreq[i]=fq;
        }
        for(int s=1;s<=S;s++) f[s]=-1;
        f[S]=DEAD;
        for(int t=DEAD;t>=0;t--){
            for(int i=0;i<C;i++){
                int u=cu[i], v=cv[i];
                if(f[u]>=t) continue;
                if(t<cfirst[i]) continue;
                if(cfreq[i]<=0) continue;
                if(((t-cfirst[i])%cfreq[i])!=0) continue;
                int arr=t+ctt[i];
                if(f[v]>=0 && arr<=f[v]) f[u]=t;
            }
        }
        if(!first) printf("\n");
        first=0;
        for(int i=0;i<R;i++){
            int st,walk;
            scanf("%d %d",&st,&walk);
            if(f[st]<0) printf("Doomed to be late\n");
            else {
                int t=f[st]-walk;
                if(t<0){ printf("Doomed to be late\n"); continue; }
                printf("Leave no later than %02d:%02d\n", t/60, t%60);
            }
        }
    }
    return 0;
}
