#include <bits/stdc++.h>
using namespace std;
int main(){
    int T;
    if(scanf("%d",&T)!=1) return 0;
    for(int tc=1;tc<=T;tc++){
        double p0,p1,t,p;
        scanf("%lf %lf %lf %lf",&p0,&p1,&t,&p);
        double ans;
        if(fabs(p-p0)<1e-12) ans=0.0;
        else ans = t * log(p/p0) / log(p1/p0);
        printf("Scenario #%d: %.2f\n", tc, ans);
    }
    return 0;
}
