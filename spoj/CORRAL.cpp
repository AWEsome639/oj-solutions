#include <cstdio>
#include <algorithm>
using namespace std;

struct Seg { long long x, e; };
static Seg seg[200005];
static int preIdx[200005];
static int nxt[200005];
static int up[18][200005];

int main(){
    long long C; int M;
    if(scanf("%lld %d",&C,&M)!=2) return 0;
    for(int i=0;i<M;i++){
        long long x,l;
        scanf("%lld %lld",&x,&l);
        seg[i].x = x; seg[i].e = x + l;
    }
    // sort by start
    sort(seg, seg+M, [](const Seg&a, const Seg&b){ return a.x < b.x; });
    for(int i=0;i<M;i++){
        seg[M+i].x = seg[i].x + C;
        seg[M+i].e = seg[i].e + C;
    }
    int N=2*M;
    // prefix max end index
    long long best=-1; int bi=-1;
    for(int i=0;i<N;i++){
        if(seg[i].e > best){ best = seg[i].e; bi = i; }
        preIdx[i] = bi;
    }
    for(int i=0;i<N;i++){
        // farthest reach achievable starting from interval i (chained one step)
        int lo=0, hi=N-1, p=-1;
        while(lo<=hi){ int mid=(lo+hi)/2; if(seg[mid].x <= seg[i].e){ p=mid; lo=mid+1; } else hi=mid-1; }
        nxt[i] = (p>=0)? preIdx[p] : i;
    }
    for(int i=0;i<N;i++) up[0][i]=nxt[i];
    for(int k=1;k<18;k++) for(int i=0;i<N;i++) up[k][i]=up[k-1][up[k-1][i]];
    int ans = 1<<30;
    for(int i=0;i<M;i++){
        long long target = seg[i].x + C;
        if(seg[i].e >= target){ ans = 1; break; }
        int cur=i, cnt=1;
        for(int k=17;k>=0;k--){
            int nx = up[k][cur];
            if(nx!=cur && seg[nx].e < target){ cur=nx; cnt += (1<<k); }
        }
        int nx = nxt[cur];
        if(seg[nx].e >= target) ans = min(ans, cnt+1);
    }
    printf("%d\n", ans);
    return 0;
}
