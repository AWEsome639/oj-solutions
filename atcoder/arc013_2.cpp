#include <cstdio>
#include <algorithm>
using namespace std;
int main(){int c;if(scanf("%d",&c)!=1)return 0;long long m[3]={0,0,0};
for(int i=0;i<c;i++){long long d[3];for(int j=0;j<3;j++)scanf("%lld",&d[j]);sort(d,d+3);
 for(int j=0;j<3;j++)if(d[j]>m[j])m[j]=d[j];}
printf("%lld\n",m[0]*m[1]*m[2]);return 0;}
