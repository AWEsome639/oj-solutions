#include <cstdio>
#include <vector>
using namespace std;
int ce[100005],co[100005];
int main(){int n;if(scanf("%d",&n)!=1)return 0;
for(int i=0;i<n;i++){int v;scanf("%d",&v);if(i%2)co[v]++;else ce[v]++;}
int be1=0,be2=0,bo1=0,bo2=0;
for(int v=1;v<=100000;v++){
 if(ce[v]>ce[be1]){be2=be1;be1=v;}else if(ce[v]>ce[be2]&&v!=be1)be2=v;
 if(co[v]>co[bo1]){bo2=bo1;bo1=v;}else if(co[v]>co[bo2]&&v!=bo1)bo2=v;}
if(be2==0)be2=be1;
if(bo2==0)bo2=bo1;
int half=n/2;
int best=-1;
int ev[2]={be1,be2},od[2]={bo1,bo2};
if(ev[0]==0)ev[0]=ev[1];
if(od[0]==0)od[0]=od[1];
for(int i=0;i<2;i++)for(int j=0;j<2;j++){
 if(ev[i]==od[j])continue;
 int cost=half-(ev[i]?ce[ev[i]]:0)+half-(od[j]?co[od[j]]:0);
 if(best<0||cost<best)best=cost;}
if(best<0)best=half;
printf("%d\n",best);
return 0;}
