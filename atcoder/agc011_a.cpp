#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;
int main(){int n,C,K;if(scanf("%d %d %d",&n,&C,&K)!=3)return 0;
vector<long long>t(n);
for(int i=0;i<n;i++)scanf("%lld",&t[i]);
sort(t.begin(),t.end());
int ans=0,i=0;
while(i<n){long long lim=t[i]+K;int cnt=0;
 while(i<n&&cnt<C&&t[i]<=lim){cnt++;i++;}
 ans++;}
printf("%d\n",ans);
return 0;}
