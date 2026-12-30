#include <cstdio>
#include <vector>
using namespace std;
int main(){int n;if(scanf("%d",&n)!=1)return 0;vector<long long> a(n);for(int i=0;i<n;i++)scanf("%lld",&a[i]);vector<int> v(n,0);bool gold=true;for(int i=0;i+1<n;i++){if(gold&&a[i]>a[i+1]){v[i]=1;gold=false;}else if(!gold&&a[i]<a[i+1]){v[i]=1;gold=true;}}if(!gold)v[n-1]=1;for(int i=0;i<n;i++)printf(i?" %d":"%d",v[i]);printf("\n");return 0;}
