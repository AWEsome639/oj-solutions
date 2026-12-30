#include <cstdio>
#include <cmath>
#include <vector>
#include <algorithm>
using namespace std;
int par[16];
int find(int x){ while(par[x]!=x){ par[x]=par[par[x]]; x=par[x]; } return x; }
int main(){
    int T; if(scanf("%d",&T)!=1) return 0;
    while(T--){
        int w,l,b; scanf("%d %d %d",&w,&l,&b);
        vector<double> x(b),y(b),r(b);
        for(int i=0;i<b;i++){ scanf("%lf %lf %lf",&x[i],&y[i],&r[i]); }
        for(int i=0;i<b;i++) par[i]=i;
        for(int i=0;i<b;i++) for(int j=i+1;j<b;j++){
            double d=sqrt((x[i]-x[j])*(x[i]-x[j])+(y[i]-y[j])*(y[i]-y[j]));
            if(d <= r[i]+r[j]+1e-12){ int a=find(i), c=find(j); if(a!=c) par[a]=c; }
        }
        vector<char> touchL(b,0), touchR(b,0);
        for(int i=0;i<b;i++){
            int c=find(i);
            if(x[i]-r[i] <= 1e-12) touchL[c]=1;
            if(x[i]+r[i] >= w-1e-12) touchR[c]=1;
        }
        double best = w/2.0;
        for(int i=0;i<b;i++){
            int ci=find(i);
            if(touchR[ci]){
                // bomb touches left wall and overlaps hole i
                double need = (x[i]-r[i])/2.0;
                best = min(best, need);
            }
            if(touchL[ci]){
                double need = ((double)w - x[i] - r[i])/2.0;
                best = min(best, need);
            }
        }
        for(int i=0;i<b;i++) for(int j=0;j<b;j++){
            if(!touchL[find(i)] || !touchR[find(j)]) continue;
            double d=sqrt((x[i]-x[j])*(x[i]-x[j])+(y[i]-y[j])*(y[i]-y[j]));
            double need=(d - r[i] - r[j])/2.0;
            best = min(best, need);
        }
        if(best<0) best=0;
        long long ans=(long long)ceil(best-1e-9);
        if(ans<0) ans=0;
        printf("%lld\n", ans);
    }
    return 0;
}
