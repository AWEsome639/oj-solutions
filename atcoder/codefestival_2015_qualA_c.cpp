#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;
int main(){int n;long long T;if(scanf("%d %lld",&n,&T)!=2)return 0;
vector<long long> d(n);long long sumA=0,sumB=0;
for(int i=0;i<n;i++){long long a,b;scanf("%lld %lld",&a,&b);sumA+=a;sumB+=b;d[i]=a-b;}
if(sumB>T){printf("-1\n");return 0;}
long long need=sumA-T;if(need<=0){printf("0\n");return 0;}
sort(d.begin(),d.end(),greater<long long>());
long long have=0;int cnt=0;for(int i=0;i<n&&have<need;i++){have+=d[i];cnt++;}
printf("%d\n",cnt);return 0;}
