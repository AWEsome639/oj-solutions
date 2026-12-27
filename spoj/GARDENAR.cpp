#include <bits/stdc++.h>
using namespace std;
int main(){
    int t;
    if(scanf("%d",&t)!=1) return 0;
    while(t--){
        long double a,b,c;
        scanf("%Lf %Lf %Lf",&a,&b,&c);
        long double s=(a+b+c)/2.0L;
        long double area=sqrtl(s*(s-a)*(s-b)*(s-c));
        long double sq = (a*a+b*b+c*c + 4.0L*sqrtl(3.0L)*area)/2.0L;
        long double ans = sqrtl(3.0L)/4.0L * sq;
        printf("%.2Lf\n", ans);
    }
    return 0;
}
