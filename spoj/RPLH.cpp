#include <bits/stdc++.h>
using namespace std;
int main(){
    int T;
    if(scanf("%d",&T)!=1) return 0;
    const double g = 9.806;
    const double PI = 2.0 * acos(0.0);
    for(int tc=1; tc<=T; tc++){
        double Ta, Sp;
        scanf("%lf %lf",&Ta,&Sp);
        double s = Ta * g / (Sp * Sp);
        printf("Scenario #%d: ", tc);
        if(s > 1.0) printf("-1\n");
        else {
            double rad = 0.5 * asin(s);
            double deg = rad * 180.0 / PI;
            printf("%.2f\n", deg);
        }
    }
    return 0;
}
