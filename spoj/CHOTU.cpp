#include <bits/stdc++.h>
using namespace std;
int main(){
    int t;
    if(scanf("%d",&t)!=1) return 0;
    while(t--){
        double X,Y;
        scanf("%lf %lf",&X,&Y);
        double ans = 2.0 * sqrt(X*X - Y*Y);
        printf("%.3f\n", ans);
    }
    return 0;
}
