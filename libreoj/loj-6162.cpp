#include <bits/stdc++.h>
using namespace std;
int main(){int n;double v,u;if(scanf("%d %lf %lf",&n,&v,&u)!=3)return 0;vector<double> c(n),d(n);for(int i=0;i<n;i++)scanf("%lf",&c[i]);for(int i=0;i<n;i++)scanf("%lf",&d[i]);
 double ans=0;for(int i=0;i<n;i++)for(int j=0;j<n;j++)ans+=1.0/(c[i]-j*d[i]-v);
 ans*=u;printf("%.3f\n",ans);return 0;}
