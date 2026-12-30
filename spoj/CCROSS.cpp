#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;
typedef long long ll;
const ll INF=(ll)4e18;
int main(){
    int T; if(scanf("%d",&T)!=1) return 0;
    while(T--){
        int n; ll d; scanf("%d %lld",&n,&d);
        vector<ll> h(n+1);
        for(int i=1;i<=n;i++) scanf("%lld",&h[i]);
        vector<ll> C;
        C.reserve((size_t)n*2*n+10);
        ll span=(ll)(n)*d;
        for(int j=1;j<=n;j++) for(int k=-n;k<=n;k++){
            ll v=h[j]+(ll)k*d;
            if(v<0) continue;
            if(v < h[1]-span || v > h[1]+span) continue;
            if(v < h[n]-span || v > h[n]+span) continue;
            C.push_back(v);
        }
        sort(C.begin(),C.end()); C.erase(unique(C.begin(),C.end()),C.end());
        int m=(int)C.size();
        if(m==0){ printf("impossible\n"); continue; }
        vector<ll> prev(m,INF), cur(m,INF);
        int i0=(int)(lower_bound(C.begin(),C.end(),h[1])-C.begin());
        prev[i0]=0;
        vector<int> dq(m);
        for(int i=2;i<=n;i++){
            int head=0,tail=0,l=0,r=-1;
            for(int t=0;t<m;t++){
                ll lo=C[t]-d, hi=C[t]+d;
                while(r+1<m && C[r+1]<=hi){ r++; while(head<tail && prev[dq[tail-1]]>=prev[r]) tail--; dq[tail++]=r; }
                while(l<m && C[l]<lo){ l++; }
                while(head<tail && dq[head]<l) head++;
                ll best = (head<tail)? prev[dq[head]] : INF;
                cur[t] = (best>=INF)? INF : best + llabs(C[t]-h[i]);
            }
            prev.swap(cur);
        }
        int iN=(int)(lower_bound(C.begin(),C.end(),h[n])-C.begin());
        ll ans = (iN<m)? prev[iN] : INF;
        if(ans>=INF) printf("impossible\n");
        else printf("%lld\n", ans);
    }
    return 0;
}
