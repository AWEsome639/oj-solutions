#include <bits/stdc++.h>
using namespace std;
int main(){int T;if(scanf("%d",&T)!=1)return 0;for(int tc=1;tc<=T;tc++){double X,Y;scanf("%lf %lf",&X,&Y);long double ang=(long double)Y*acosl(-1.0L)/180.0L;long double hyp=(long double)X/sinl(ang);long double r=roundl(hyp);printf("Case %d: ",tc);if(fabsl(hyp-r)<1e-9L)printf("%lld\n",(long long)r);else printf("%.6Lf\n",hyp);}return 0;}
