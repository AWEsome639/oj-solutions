#include <cstdio>
#include <vector>
using namespace std;
int main(){int T;if(scanf("%d",&T)!=1)return 0;
while(T--){int n;if(scanf("%d",&n)!=1)return 0;
long long F=0,D=0,Y0=0,hi=0;
for(int i=0;i<n;i++){long long a,b,c;scanf("%lld %lld %lld",&a,&b,&c);
 long long f=a; long long room=b-c; if(room<0)room=0; if(f>room)f=room;
 long long ab=a<b?a:b;
 F+=f; D+=ab-f; Y0+= (b<c?b:c); hi+=ab;}
long long lo=0,h=hi,ans=0;
while(lo<=h){long long R=(lo+h)/2;bool ok;
 if(R<=F) ok=(Y0>=R);
 else if(R>F+D) ok=false;
 else ok=(Y0-(R-F)>=R);
 if(ok){ans=R;lo=R+1;} else h=R-1;}
printf("%lld\n",ans);}
return 0;}
