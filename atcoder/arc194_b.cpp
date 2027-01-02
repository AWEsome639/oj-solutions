#include <bits/stdc++.h>
using namespace std;
int n;
vector<int> bit;
void upd(int i,int v){ for(;i<=n;i+=i&-i) bit[i]+=v; }
int qry(int i){ int s=0; for(;i>0;i-=i&-i) s+=bit[i]; return s; }
int main(){
    scanf("%d",&n);
    vector<int> pos(n+1);
    for(int i=1;i<=n;i++){ int p; scanf("%d",&p); pos[p]=i; }
    bit.assign(n+1,0);
    for(int i=1;i<=n;i++) upd(i,1);
    long long cost=0;
    for(int v=n;v>=1;v--){
        int p=qry(pos[v]);
        long long a=min(p,v), b=max(p,v);
        cost += (a+b-1)*(b-a)/2;
        upd(pos[v],-1);
    }
    printf("%lld\n",cost);
    return 0;
}
