#include <bits/stdc++.h>
using namespace std;
int N,Q;
int c[500005];
vector<pair<int,int>> qs[500005];
int ans[500005];
int bit[500005];
void upd(int i,int v){ for(;i<=N;i+=i&-i) bit[i]+=v; }
int qry(int i){ int s=0; for(;i>0;i-=i&-i) s+=bit[i]; return s; }
int main(){
    scanf("%d %d",&N,&Q);
    for(int i=1;i<=N;i++) scanf("%d",&c[i]);
    for(int i=0;i<Q;i++){int l,r;scanf("%d %d",&l,&r); qs[r].push_back({l,i});}
    vector<int> last(N+1,0);
    for(int r=1;r<=N;r++){
        if(last[c[r]]) upd(last[c[r]],-1);
        last[c[r]]=r; upd(r,1);
        for(auto&p:qs[r]) ans[p.second]=qry(r)-qry(p.first-1);
    }
    for(int i=0;i<Q;i++) printf("%d\n",ans[i]);
    return 0;
}
