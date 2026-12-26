#include <bits/stdc++.h>
using namespace std;
int main(){
    int T;
    if(scanf("%d",&T)!=1) return 0;
    while(T--){
        double R; scanf("%lf",&R);
        double V = 8.0*(2.0-sqrt(2.0))*R*R*R;
        printf("%.4f\n", V);
    }
    return 0;
}
