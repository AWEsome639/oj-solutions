#include <bits/stdc++.h>
using namespace std;
int main(){
    long double n,m,d; if(scanf("%Lf %Lf %Lf",&n,&m,&d)!=3) return 1;
    long double p;
    if(d==0) p=1.0L/n;
    else p=2.0L*(n-d)/(n*n);
    long double ans=(m-1)*p;
    printf("%.10Lf\n",ans);
    return 0;
}
