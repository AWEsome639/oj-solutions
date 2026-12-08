#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;
struct P{ int id; long long s, w; };
int main(){
    int n,r,q;
    if(scanf("%d %d %d",&n,&r,&q)!=3)return 0;
    int tot=2*n;
    vector<P> a(tot);
    for(int i=0;i<tot;i++){ if(scanf("%lld",&a[i].s)!=1) return 0; a[i].id=i+1; }
    for(int i=0;i<tot;i++){ if(scanf("%lld",&a[i].w)!=1) return 0; }
    auto cmp=[](const P&x,const P&y){ if(x.s!=y.s) return x.s>y.s; return x.id<y.id; };
    sort(a.begin(), a.end(), cmp);
    vector<P> win(n), lose(n);
    for(int rd=0;rd<r;rd++){
        for(int i=0;i<n;i++){
            P &x=a[2*i], &y=a[2*i+1];
            if(x.w>y.w){ x.s++; win[i]=x; lose[i]=y; }
            else { y.s++; win[i]=y; lose[i]=x; }
        }
        merge(win.begin(),win.end(), lose.begin(),lose.end(), a.begin(), cmp);
    }
    printf("%d\n", a[q-1].id);
    return 0;
}
