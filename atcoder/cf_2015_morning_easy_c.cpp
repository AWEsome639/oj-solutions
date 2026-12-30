#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;
int main(){long long n,K,M,R;if(scanf("%lld %lld %lld %lld",&n,&K,&M,&R)!=4)return 0;
vector<long long>s(n-1);
for(long long i=0;i<n-1;i++)scanf("%lld",&s[i]);
sort(s.rbegin(),s.rend());
long long need=K*R;
long long sumK=0;
for(long long i=0;i<K&&i<n-1;i++)sumK+=s[i];
if(sumK>=need){printf("0\n");return 0;}
long long sumK1=0;
for(long long i=0;i<K-1&&i<n-1;i++)sumK1+=s[i];
long long x=need-sumK1;
if(x>M)printf("-1\n");else printf("%lld\n",x);
return 0;}
