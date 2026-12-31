#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int n,m;
ll fw[200005];
void upd(int i,ll d){for(;i<=n;i+=i&-i) fw[i]+=d;}
ll qry(int i){ll s=0;for(;i>0;i-=i&-i) s+=fw[i];return s;}
int main(){
    if(scanf("%d %d",&n,&m)!=2) return 0;
    for(int i=1;i<=n;i++){ll v; if(scanf("%lld",&v)!=1) return 0; upd(i,v);}
    static ll cur[200005];
    for(int i=1;i<=n;i++) cur[i]=qry(i)-qry(i-1);
    for(int t=0;t<m;t++){
        int ty,a; ll b;
        if(scanf("%d %d %lld",&ty,&a,&b)!=3) return 0;
        if(ty==1){ upd(a,b-cur[a]); cur[a]=b; }
        else printf("%lld\n", qry((int)b)-qry(a-1));
    }
    return 0;
}
