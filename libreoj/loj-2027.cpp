#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static const ll MOD = 1000000007;
int n;
vector<pair<int,int>> comps[17];
int ord[17]; int cn;
ll L[17][17];
ll tmp[17][17];
ll dets[17][17];
static inline ll modpow(ll b, ll e){ ll r=1; b%=MOD; while(e){ if(e&1) r=r*b%MOD; b=b*b%MOD; e>>=1; } return r; }
int detk;
ll ans=0;
static inline ll det(){
    int k=n-1;
    for(int i=0;i<k;i++) for(int j=0;j<k;j++) dets[i][j]=L[i][j]%MOD;
    ll res=1;
    for(int i=0;i<k;i++){
        int piv=-1;
        for(int r=i;r<k;r++) if(dets[r][i]){ piv=r; break; }
        if(piv<0) return 0;
        if(piv!=i){ for(int c=i;c<k;c++) swap(dets[i][c],dets[piv][c]); res = (MOD-res)%MOD; }
        ll pv = dets[i][i];
        res = res*pv%MOD;
        ll inv = modpow(pv, MOD-2);
        for(int r=i+1;r<k;r++){
            ll f = dets[r][i]*inv%MOD;
            if(!f) continue;
            for(int c=i+1;c<k;c++){
                dets[r][c] = (dets[r][c] - f*dets[i][c])%MOD;
                if(dets[r][c]<0) dets[r][c]+=MOD;
            }
            dets[r][i]=0;
        }
    }
    return res;
}
void dfs(int i, int cntsel){
    if(i==cn){
        ll d = det();
        if(d){
            if(((cn-cntsel)&1)) ans = (ans - d + MOD)%MOD;
            else ans = (ans + d)%MOD;
        }
        return;
    }
    // exclude company ord[i]
    dfs(i+1, cntsel);
    // include
    int c=ord[i];
    for(auto &e: comps[c]){
        int u=e.first, v=e.second;
        L[u][u]++; L[v][v]++; L[u][v]--; L[v][u]--;
    }
    dfs(i+1, cntsel+1);
    for(auto &e: comps[c]){
        int u=e.first, v=e.second;
        L[u][u]--; L[v][v]--; L[u][v]++; L[v][u]++;
    }
}
int main(){
    if(scanf("%d",&n)!=1) return 0;
    for(int i=0;i<n-1;i++){
        int m; scanf("%d",&m);
        for(int j=0;j<m;j++){ int u,v; scanf("%d %d",&u,&v); u--; v--; comps[i].push_back({u,v}); }
    }
    cn=n-1;
    for(int i=0;i<cn;i++) ord[i]=i;
    // sort by edge count descending (biggest first => cheaper incremental)
    sort(ord, ord+cn, [](int a,int b){ return comps[a].size() > comps[b].size(); });
    if(n==1){ printf("1\n"); return 0; }
    dfs(0,0);
    printf("%lld\n", ans%MOD);
    return 0;
}
