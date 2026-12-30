#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;
int main(){int n,k;if(scanf("%d %d",&n,&k)!=2)return 0;
vector<int> r(n);
for(int i=0;i<n;i++)scanf("%d",&r[i]);
sort(r.begin(),r.end());
double x=0;
for(int i=n-k;i<n;i++)x=(x+r[i])/2.0;
printf("%.10f\n",x);
return 0;}
