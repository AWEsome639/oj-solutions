#include <cstdio>
#include <cstring>
#include <vector>
#include <algorithm>
using namespace std;
typedef long long ll;
static const int MAXN = 5005;
static const int MAXE = 260005;
int hd[MAXN], to[MAXE], nx[MAXE], ecnt;
ll cp[MAXE];
void addarc(int u, int v, ll c){ to[ecnt]=v; cp[ecnt]=c; nx[ecnt]=hd[u]; hd[u]=ecnt++; }
void addund(int u, int v, ll c){ addarc(u,v,c); addarc(v,u,0); addarc(v,u,c); addarc(u,v,0); }
int n, N;
ll exc[MAXN];
int hei[MAXN], cntH[MAXN*2+10], cur[MAXN];
char act[MAXN];
vector<vector<int> > bucket;
int maxh;
static void init(int n_){ n=n_; ecnt=0; memset(hd,-1,sizeof(int)*(n+2)); }
int main(){
    int M; if(scanf("%d %d",&N,&M)!=2) return 0;
    init(N);
    for(int i=0;i<M;i++){ int a,b; ll c; scanf("%d %d %lld",&a,&b,&c);
        if(a==b) continue; addund(a,b,c); }
    int s=1,t=N;
    int H=2*n+3;
    bucket.assign(H, vector<int>());
    for(int i=1;i<=n;i++){ exc[i]=0; hei[i]=0; cur[i]=hd[i]; act[i]=0; }
    memset(cntH,0,sizeof(cntH));
    hei[s]=n; cntH[n]=1; cntH[0]=n-1;
    maxh=0;
    for(int e=hd[s];e!=-1;e=nx[e]){
        if(cp[e]<=0) continue;
        int v=to[e]; ll d=cp[e];
        cp[e]-=d; cp[e^1]+=d;
        exc[v]+=d;
        if(v!=t && !act[v] && exc[v]>0){ act[v]=1; bucket[0].push_back(v); }
    }
    int remaining=n-2;
    while(maxh>=0){
        while(maxh>=0 && bucket[maxh].empty()) maxh--;
        if(maxh<0) break;
        int v=bucket[maxh].back(); bucket[maxh].pop_back(); act[v]=0;
        if(hei[v]!=maxh) continue;
        while(exc[v]>0){
            int e=cur[v];
            while(e!=-1 && (cp[e]<=0 || hei[to[e]]+1!=hei[v])) e=nx[e];
            cur[v]=e;
            if(e==-1){
                int nh=n+1;
                for(int i=hd[v];i!=-1;i=nx[i]) if(cp[i]>0) nh=min(nh,hei[to[i]]+1);
                int oh=hei[v];
                cntH[oh]--;
                if(cntH[oh]==0){
                    for(int u=1;u<=n;u++) if(u!=s && hei[u]>oh && hei[u]<=n){
                        cntH[hei[u]]--; hei[u]=n+1; cntH[n+1]++;
                    }
                }
                hei[v]=nh; cntH[nh]++;
                cur[v]=hd[v];
                if(nh>n){ exc[s]+=exc[v]; exc[v]=0; break; }
                maxh=nh;
            } else {
                int u=to[e];
                ll d=min(exc[v], cp[e]);
                cp[e]-=d; cp[e^1]+=d;
                exc[v]-=d; exc[u]+=d;
                if(u!=s && u!=t && !act[u] && exc[u]>0 && hei[u]<=n){
                    act[u]=1; bucket[hei[u]].push_back(u);
                    if(hei[u]>maxh) maxh=hei[u];
                }
            }
        }
        if(exc[v]>0 && hei[v]<=n && !act[v]){ act[v]=1; bucket[hei[v]].push_back(v); if(hei[v]>maxh) maxh=hei[v]; }
    }
    printf("%lld\n", exc[t]);
    return 0;
}
