#include <cstdio>
#include <algorithm>
#include <vector>
using namespace std;
struct Troop{ int t,c,s; };
static bool cmp(const Troop&a,const Troop&b){ return a.t<b.t; }
int main(){
    int K; if(scanf("%d",&K)!=1) return 0;
    vector<Troop> tr;
    long long cnt[105];
    while(K--){
        int n; scanf("%d",&n);
        tr.clear();
        for(int i=0;i<n;i++){ int c,t,s; scanf("%d %d %d",&c,&t,&s); tr.push_back(Troop{t,c,s}); }
        sort(tr.begin(),tr.end(),cmp);
        for(int v=0;v<105;v++) cnt[v]=0;
        long long total=0;
        for(size_t i=0;i<tr.size();i++){
            int cap = tr[i].c < tr[i].t ? tr[i].c : tr[i].t;
            int val = tr[i].s; if(val<0) val=0; if(val>104) val=104;
            cnt[val]+=cap; total+=cap;
            while(total > tr[i].t){
                long long need = total - tr[i].t;
                int v=1; while(v<105 && cnt[v]==0) v++;
                if(v>=105) { total = tr[i].t; break; }
                long long rem = cnt[v]<need? cnt[v] : need;
                cnt[v]-=rem; total-=rem;
            }
        }
        long long ans=0;
        for(int v=1;v<105;v++) ans += (long long)v*cnt[v];
        printf("%lld\n", ans);
    }
    return 0;
}
