// LOJ 2009 任意起点版
#include <cstdio>
#include <cstdlib>
#include <vector>
#include <algorithm>
using namespace std;
typedef long long ll;
static const ll INF = (ll)4e18;

int n;
vector<ll> A, w;
vector<int> dep;
vector<ll> off, F, E, in;

ll getF(int u,int h){ return F[off[u]+h]; }
ll getE(int u,int h){ return E[off[u]+h]; }

void solve(){
    dep.assign(n+2,0);
    for(int i=2;i<=n;i++) dep[i]=dep[i/2]+1;
    off.assign(n+2,0);
    ll tot=0;
    for(int i=1;i<=n;i++){ off[i]=tot; tot+=dep[i]+2; }
    F.assign(tot,0); E.assign(tot,0); in.assign(n+2,0);
    for(int u=n;u>=1;u--){
        int l=2*u, r=2*u+1;
        bool hasl=(l<=n), hasr=(r<=n);
        if(!hasl){
            int c=u; ll d=0;
            for(int h=1;c!=1;h++){
                int prev=c; d+=w[prev]; c/=2;
                int x=(prev&1)?prev-1:prev+1;
                F[off[u]+h]=(x>=1&&x<=n)?d*A[x]:0;
                E[off[u]+h]=d*A[c];
            }
        } else if(!hasr){
            for(int h=1;h<=dep[u];h++){
                F[off[u]+h]=w[l]*A[l]+F[off[l]+h+1];
                E[off[u]+h]=w[l]*A[l]+E[off[l]+h+1];
            }
            in[u]=w[l]*A[l]+in[l];
        } else {
            ll wl=w[l]*A[l], wr=w[r]*A[r];
            for(int h=1;h<=dep[u];h++){
                ll x1=wl+F[off[l]+1]+wr+F[off[r]+h+1];
                ll x2=wr+F[off[r]+1]+wl+F[off[l]+h+1];
                F[off[u]+h]=min(x1,x2);
                ll y1=wl+F[off[l]+1]+wr+E[off[r]+h+1];
                ll y2=wr+F[off[r]+1]+wl+E[off[l]+h+1];
                E[off[u]+h]=min(y1,y2);
            }
            ll a1=wl+F[off[l]+1]+wr+in[r];
            ll a2=wr+F[off[r]+1]+wl+in[l];
            in[u]=min(a1,a2);
        }
    }
    ll ans=in[1];
    for(int s=2;s<=n;s++){
        int d=dep[s];
        if(n%2==0 && s==n){
            int u0=n/2, g=u0/2, q1=(u0&1)?u0-1:u0+1;
            ll total = w[n]*A[u0] + w[u0]*A[g]; // 先点 u0，再点 g
            int q=q1;
            while(true){
                total += w[q]*A[q];
                if(dep[q]==1){ total += in[q]; break; }
                total += E[off[q]+2];
                int p=q/2;
                q=(p&1)?p-1:p+1; // 下一块是 parent(q) 的兄弟
            }
            ans=min(ans,total);
            continue;
        }
        ll total = E[off[s]+1];
        int q=(s&1)?s-1:s+1;
        while(true){
            total += w[q]*A[q];
            if(dep[q]==1){ total += in[q]; break; }
            total += E[off[q]+2];
            int p=q/2;
            q=(p&1)?p-1:p+1; // 下一块是 parent(q) 的兄弟
        }
        ans=min(ans,total);
    }
    printf("%lld\n",ans);
}
int main(){
    if(scanf("%d",&n)!=1) return 0;
    A.assign(n+2,0); w.assign(n+2,0);
    for(int i=1;i<=n;i++) scanf("%lld",&A[i]);
    for(int i=2;i<=n;i++) scanf("%lld",&w[i]);
    if(n==1){ printf("0\n"); return 0; }
    if(n==2){ printf("%lld\n",min(w[2]*A[1],w[2]*A[2])); return 0; }
    solve();
    return 0;
}
