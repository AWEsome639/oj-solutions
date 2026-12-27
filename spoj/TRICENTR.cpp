#include <bits/stdc++.h>
using namespace std;
int main(){
    int n;
    if(scanf("%d",&n)!=1) return 0;
    while(n--){
        long double a,da,db,dc;
        scanf("%Lf %Lf %Lf %Lf",&a,&da,&db,&dc);
        long double S = 1.5L * a * da;
        long double b = 2.0L * S / (3.0L * db);
        long double c = 2.0L * S / (3.0L * dc);
        long double R = a * b * c / (4.0L * S);
        long double oh2 = 9.0L * R * R - (a*a + b*b + c*c);
        if(oh2 < 0 && oh2 > -1e-6L * R * R) oh2 = 0;
        long double oh = sqrt(max((long double)0, oh2));
        long double hg = 2.0L / 3.0L * oh;
        printf("%.3Lf %.3Lf\n", S, hg);
    }
    return 0;
}
