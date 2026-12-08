#include <cstdio>
#include <vector>
#include <queue>
#include <cstring>
static const int MAXN=100005,MAXM=200005;
static int head[MAXN],nxt[MAXM],to[MAXM],wt[MAXM],ecnt=0;
static int rhead[MAXN],rnxt[MAXM],rto[MAXM],rwt[MAXM],rcnt=0;
static int indeg[MAXN],rdindeg[MAXN];
static void add(int u,int v,int w){to[ecnt]=v;wt[ecnt]=w;nxt[ecnt]=head[u];head[u]=ecnt++;
 rto[rcnt]=u;rwt[rcnt]=w;rnxt[rcnt]=rhead[v];rhead[v]=rcnt++;indeg[v]++;rdindeg[u]++;}
int main(){int n,m;if(scanf("%d",&n)!=1)return 0;if(scanf("%d",&m)!=1)return 0;
for(int i=0;i<m;i++){int a,b,c;scanf("%d %d %d",&a,&b,&c);if(a>=1&&a<=n&&b>=1&&b<=n)add(a,b,c);}
static int d1[MAXN];for(int i=1;i<=n;i++)d1[i]=-1;d1[1]=0;
static int ind[MAXN];memcpy(ind,indeg,sizeof(int)*(n+1));
std::queue<int> q;for(int i=1;i<=n;i++)if(ind[i]==0)q.push(i);
while(!q.empty()){int u=q.front();q.pop();for(int e=head[u];e!=-1;e=nxt[e]){int v=to[e];if(d1[u]>=0&&d1[u]+wt[e]>d1[v])d1[v]=d1[u]+wt[e];if(--ind[v]==0)q.push(v);}}
static int d2[MAXN];for(int i=1;i<=n;i++)d2[i]=-1;d2[n]=0;
static int rd[MAXN];memcpy(rd,rdindeg,sizeof(int)*(n+1));
std::queue<int> q2;for(int i=1;i<=n;i++)if(rd[i]==0)q2.push(i);
while(!q2.empty()){int u=q2.front();q2.pop();for(int e=rhead[u];e!=-1;e=rnxt[e]){int p=rto[e];if(d2[u]>=0&&d2[u]+rwt[e]>d2[p])d2[p]=d2[u]+rwt[e];if(--rd[p]==0)q2.push(p);}}
int total=d1[n];
printf("%d\n",total);
for(int i=1;i<=n;i++)if(d1[i]>=0&&d2[i]>=0&&d1[i]+d2[i]==total)printf("%d ",i);
printf("\n");return 0;}
