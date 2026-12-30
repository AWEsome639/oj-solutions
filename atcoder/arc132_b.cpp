#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;
int main(){int n;if(scanf("%d",&n)!=1)return 0;vector<int>p(n);int pos1=-1,posn=-1;
for(int i=0;i<n;i++){scanf("%d",&p[i]);if(p[i]==1)pos1=i;if(p[i]==n)posn=i;}
long long INF=1000000000000LL,best=INF;
bool ok1=true;for(int i=0;i<n;i++)if(p[(i+pos1)%n]!=i+1){ok1=false;break;}
if(ok1){long long c1=min((long long)pos1,(long long)(n-pos1)+2);best=min(best,c1);}
bool ok2=true;for(int i=0;i<n;i++)if(p[(i+posn)%n]!=n-i){ok2=false;break;}
if(ok2){long long c2=min((long long)posn+1,(long long)(n-posn)+1);best=min(best,c2);}
printf("%lld\n",best);return 0;}
