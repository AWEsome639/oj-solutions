#include <bits/stdc++.h>
using namespace std;
int main(){
    int V,H;
    while(scanf("%d %d",&V,&H)==2){
        if(V==-1 && H==-1) break;
        long double v=V, h=H, g=9.8L;
        long double r = v/g * sqrtl(v*v + 2.0L*g*h);
        printf("%.6Lf\n", r);
    }
    return 0;
}
