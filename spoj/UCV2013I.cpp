#include <bits/stdc++.h>
using namespace std;
int main(){
    double r; int N;
    while(scanf("%lf %d",&r,&N)==2){
        if(r==0 && N==0) break;
        double R = r / sin(acos(-1.0)/(2.0*N));
        printf("%.2f\n", R);
    }
    return 0;
}
