#include <bits/stdc++.h>
using namespace std;
static double G, T;
static double memo[10][10];
static bool seen[10][10];
static double setWin(int a,int b){
    if(a>=6 && a-b>=2) return 1.0;
    if(b>=6 && b-a>=2) return 0.0;
    if(a==6 && b==6) return T;
    if(seen[a][b]) return memo[a][b];
    seen[a][b]=true;
    double r = G*setWin(a+1,b) + (1.0-G)*setWin(a,b+1);
    return memo[a][b]=r;
}
int main(){
    double p;
    while(scanf("%lf",&p)==1){
        if(p < 0) break;
        double q=1.0-p;
        double D = (p*p + q*q > 0) ? p*p/(p*p+q*q) : 0.0;
        G = pow(p,4)*(1.0 + 4.0*q + 10.0*q*q) + 20.0*pow(p,3)*pow(q,3)*D;
        // compute T cleanly
        double T7=0.0, c=1.0;
        for(int k=0;k<=5;k++){
            if(k>0) c = c*(6+k)/k;
            T7 += c*pow(q,k);
        }
        T = pow(p,7)*T7 + 924.0*pow(p,6)*pow(q,6)*D; // C(12,6)=924
        memset(seen,0,sizeof(seen));
        double S = setWin(0,0);
        double M = S*S*(3.0-2.0*S);
        printf("%.11f %.11f %.11f\n", G, S, M);
    }
    return 0;
}
