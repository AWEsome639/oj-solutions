#include <cstdio>
#include <vector>
#include <cmath>
#include <algorithm>
using namespace std;
int main(){
    int n; if(scanf("%d",&n)!=1)return 0;
    vector<double> x(n), y(n);
    for(int i=0;i<n;i++){ if(scanf("%lf %lf",&x[i],&y[i])!=2) return 0; }
    double best=1e18;
    for(int i=0;i<n;i++)for(int j=i+1;j<n;j++){
        double dx=x[i]-x[j], dy=y[i]-y[j];
        double d=dx*dx+dy*dy;
        if(d<best) best=d;
    }
    printf("%.4f\n", sqrt(best));
    return 0;
}
