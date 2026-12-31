#include <bits/stdc++.h>
using namespace std;
long long gcd2(long long a,long long b){while(b){long long t=a%b;a=b;b=t;}return a;}
int main(){int n,m;scanf("%d %d",&n,&m);vector<pair<long long,long long>>e(m);
 for(int i=0;i<m;i++){scanf("%lld %lld",&e[i].second,&e[i].first);}
 sort(e.begin(),e.end());
 long long g=n,ans=0;bool ok=false;
 for(int i=0;i<m;i++){long long g2=gcd2(g,e[i].second);if(g2<g){ans+=e[i].first*(g-g2);g=g2;}
  if(g==1){ok=true;break;}}
 if(g==1)printf("%lld\n",ans);else printf("-1\n");return 0;}
