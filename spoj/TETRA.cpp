#include <bits/stdc++.h>
using namespace std;
static long double area3(long double a,long double b,long double c){
    long double s=(a+b+c)/2.0L;
    long double v=s*(s-a)*(s-b)*(s-c);
    if(v<0 && v>-1e-12L) v=0;
    return sqrt(max((long double)0, v));
}
int main(){
    int N;
    if(scanf("%d",&N)!=1) return 0;
    while(N--){
        long double e[6];
        for(int i=0;i<6;i++){ int x; scanf("%d",&x); e[i]=x; }
        long double wx=e[0], wy=e[1], wz=e[2], xy=e[3], xz=e[4], yz=e[5];
        long double a2=wx*wx, b2=wy*wy, c2=wz*wz;
        long double g01=(a2+b2-xy*xy)/2.0L;
        long double g02=(a2+c2-xz*xz)/2.0L;
        long double g12=(b2+c2-yz*yz)/2.0L;
        long double det = a2*(b2*c2-g12*g12) - g01*(g01*c2-g12*g02) + g02*(g01*g12-b2*g02);
        if(det<0 && det>-1e-9L) det=0;
        long double V = sqrt(max((long double)0, det))/6.0L;
        long double S = area3(wx,wy,xy) + area3(wx,wz,xz) + area3(wy,wz,yz) + area3(xy,xz,yz);
        long double r = 3.0L*V/S;
        printf("%.4Lf\n", r);
    }
    return 0;
}
