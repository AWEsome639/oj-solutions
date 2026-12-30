#include <cstdio>
#include <algorithm>
#include <vector>
using namespace std;
int main(){int n;if(scanf("%d",&n)!=1)return 0;vector<long long> v;long long total=0;for(int i=0;i<n;i++){long long a,b;scanf("%lld %lld",&a,&b);total+=a;v.push_back(2*a+b);}sort(v.begin(),v.end(),greater<long long>());long long sum=0;int cnt=0;for(long long x:v){sum+=x;cnt++;if(sum>total)break;}printf("%d\n",cnt);return 0;}
