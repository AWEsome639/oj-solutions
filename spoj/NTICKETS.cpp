#include <bits/stdc++.h>
using namespace std;
static int head[100005],nxt_[200005],to_[200005],wgt[200005],ecnt;
static int dep_[100005];
static int up_[18][100005], mx_[18][100005];
static int que[100005];
static char buf[1<<25];
int main(){
    size_t len=fread(buf,1,sizeof(buf),stdin); buf[len]=0;
    char*p=buf;
    auto rd=[&]()->int{ while(*p&&(*p<'0'||*p>'9')&&*p!='-')p++; int s=1,v=0; if(*p=='-'){s=-1;p++;} while(*p>='0'&&*p<='9'){v=v*10+(*p-'0');p++;} return v*s; };
    while(true){
        int n; if(!*p) break;
        n=rd();
        if(n==0) break;
        for(int i=1;i<=n;i++) head[i]=-1;
        ecnt=0;
        for(int i=0;i<n-1;i++){
            int a=rd(),b=rd(),w=rd();
            to_[ecnt]=b;wgt[ecnt]=w;nxt_[ecnt]=head[a];head[a]=ecnt++;
            to_[ecnt]=a;wgt[ecnt]=w;nxt_[ecnt]=head[b];head[b]=ecnt++;
        }
        int hd=0,tl=0; que[tl++]=1; dep_[1]=0; up_[0][1]=1; mx_[0][1]=0;
        static char vis[100005]; memset(vis,0,sizeof(vis)); vis[1]=1;
        while(hd<tl){
            int v=que[hd++];
            for(int e=head[v];e!=-1;e=nxt_[e]){
                int u=to_[e];
                if(vis[u]) continue;
                vis[u]=1; dep_[u]=dep_[v]+1; up_[0][u]=v; mx_[0][u]=wgt[e];
                que[tl++]=u;
            }
        }
        for(int k=1;k<18;k++)for(int v=1;v<=n;v++){
            int m=up_[k-1][v];
            up_[k][v]=up_[k-1][m];
            mx_[k][v]=max(mx_[k-1][v],mx_[k-1][m]);
        }
        int q; q=rd();
        for(int i=0;i<q;i++){
            int a=rd(),b=rd();
            int ans=0;
            if(dep_[a]<dep_[b]) swap(a,b);
            int d=dep_[a]-dep_[b];
            for(int k=0;k<18;k++) if(d&(1<<k)){ ans=max(ans,mx_[k][a]); a=up_[k][a]; }
            if(a!=b){
                for(int k=17;k>=0;k--) if(up_[k][a]!=up_[k][b]){
                    ans=max(ans,max(mx_[k][a],mx_[k][b]));
                    a=up_[k][a]; b=up_[k][b];
                }
                ans=max(ans,max(mx_[0][a],mx_[0][b]));
            }
            printf("%d\n",ans);
        }
        printf("\n");
    }
    return 0;
}
