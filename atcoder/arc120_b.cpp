#include <cstdio>
#include <string>
#include <iostream>
#include <vector>
using namespace std;
const long long MOD=998244353LL;
int main(){int H,W;if(scanf("%d %d",&H,&W)!=2)return 0;
vector<string> g(H);
for(int i=0;i<H;i++)cin>>g[i];
long long ans=1;
for(int d=2;d<=H+W;d++){
 char fixed=0;bool bad=false;
 for(int i=0;i<H;i++){int j=d-i-2;if(j<0||j>=W)continue;
  char c=g[i][j];if(c=='.')continue;
  if(fixed&&fixed!=c)bad=true;else fixed=c;}
 if(bad){ans=0;break;}
 if(!fixed)ans=ans*2%MOD;}
printf("%lld\n",ans);
return 0;}
