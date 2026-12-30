#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;
int main(){int n;if(scanf("%d",&n)!=1)return 0;vector<long long> k(n-1);
for(int i=0;i<n-1;i++)scanf("%lld",&k[i]);
printf("%lld",k[0]);
for(int i=1;i<n-1;i++)printf(" %lld",min(k[i-1],k[i]));
if(n>=2)printf(" %lld",k[n-2]);
printf("\n");return 0;}
