#include <cstdio>
#include <vector>
#include <cmath>
#include <algorithm>
using namespace std;
int main(){
    int n; if(scanf("%d",&n)!=1)return 0;
    double x1,y1,x2,y2;
    if(scanf("%lf %lf %lf %lf",&x1,&y1,&x2,&y2)!=4) return 0;
    double xmin=min(x1,x2), xmax=max(x1,x2), ymin=min(y1,y2), ymax=max(y1,y2);
    vector<double> px(n), py(n);
    for(int i=0;i<n;i++){ if(scanf("%lf %lf",&px[i],&py[i])!=2) return 0; }
    vector<int> perm(n);
    for(int i=0;i<n;i++) perm[i]=i;
    double bestArea=0;
    const double INF=1e18;
    do{
        vector<double> r(n,0);
        double area=0;
        for(int t=0;t<n;t++){
            int i=perm[t];
            double rad=min(min(px[i]-xmin, xmax-px[i]), min(py[i]-ymin, ymax-py[i]));
            for(int u=0;u<t;u++){
                int j=perm[u];
                double d=hypot(px[i]-px[j], py[i]-py[j]);
                rad=min(rad, d-r[j]);
            }
            if(rad<0) rad=0;
            r[i]=rad;
            area += M_PI*rad*rad;
        }
        bestArea=max(bestArea, area);
    }while(next_permutation(perm.begin(), perm.end()));
    double box=(xmax-xmin)*(ymax-ymin);
    printf("%.0f\n", box-bestArea);
    return 0;
}
