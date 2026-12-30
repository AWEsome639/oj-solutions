#include <cstdio>
int main(){
    int n,m; static int s[200005], t[200005];
    if(scanf("%d %d",&n,&m)!=2) return 0;
    for(int i=0;i<n;i++) scanf("%d",&s[i]);
    for(int i=0;i<m;i++) scanf("%d",&t[i]);
    bool allsame=true;
    for(int i=1;i<n;i++) if(s[i]!=s[0]) allsame=false;
    if(allsame){
        bool ok=true;
        for(int i=0;i<m;i++) if(t[i]!=s[0]) ok=false;
        if(ok) printf("%d\n", m); else printf("-1\n");
        return 0;
    }
    int d=n;
    for(int i=0;i<n;i++) if(s[i]!=s[0]){ int dd = i < n-i ? i : n-i; if(dd<d) d=dd; }
    long long ans=m, cost=0;
    int tr=0; for(int i=1;i<m;i++) if(t[i]!=t[i-1]) tr++;
    if(t[0]!=s[0]){ cost += d; if(tr>0) cost += 1 + (tr-1); }
    else { if(tr>0) cost += d + (tr-1); }
    ans += cost;
    printf("%lld\n", ans);
    return 0;
}
