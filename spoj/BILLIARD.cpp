#include <bits/stdc++.h>
using namespace std;
int main(){
    long long a,b,s,m,n;
    while(scanf("%lld %lld %lld %lld %lld",&a,&b,&s,&m,&n)==5){
        if(a==0&&b==0&&s==0&&m==0&&n==0) break;
        double dx=(double)m*a, dy=(double)n*b;
        double ang=atan2(dy,dx)*180.0/acos(-1.0);
        double vel=sqrt(dx*dx+dy*dy)/(double)s;
        printf("%.2f %.2f\n",ang,vel);
    }
    return 0;
}
