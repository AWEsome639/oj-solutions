#include <cstdio>
#include <cmath>
#include <vector>
using namespace std;
static const int MAXN = 3005;
static double xs[MAXN], ys[MAXN], rs[MAXN];
static double best[MAXN];
static char used[MAXN];
int main(){
    while(true){
        int n;
        if(scanf("%d",&n)!=1) return 0;
        if(n==-1) return 0;
        for(int i=0;i<n;i++) scanf("%lf %lf %lf",&xs[i],&ys[i],&rs[i]);
        const double PI = acos(-1.0);
        for(int i=0;i<n;i++){ used[i]=0; best[i]=1e30; }
        double total=0.0;
        best[0]=0.0;
        for(int it=0;it<n;it++){
            int u=-1; double bv=1e30;
            for(int i=0;i<n;i++) if(!used[i] && best[i]<bv){ bv=best[i]; u=i; }
            if(u<0) break;
            used[u]=1; total+=bv;
            double xu=xs[u], yu=ys[u], ru=rs[u];
            for(int v=0;v<n;v++){
                if(used[v]) continue;
                double dx=xs[v]-xu, dy=ys[v]-yu;
                double d=sqrt(dx*dx+dy*dy);
                double dr=ru-rs[v];
                if(dr<0) dr=-dr;
                double sr=(ru-rs[v])/d;
                if(sr>1) sr=1; if(sr<-1) sr=-1;
                double w=2.0*sqrt(d*d-dr*dr) + PI*(ru+rs[v]) + 2.0*asin(sr)*(ru-rs[v]);
                if(w<best[v]) best[v]=w;
            }
        }
        printf("%.3f\n", total);
    }
}
