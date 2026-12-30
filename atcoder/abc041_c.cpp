#include <cstdio>
#include <algorithm>
using namespace std;
long long a[100005];
int idx[100005];
bool cmp(int x,int y){return a[x]>a[y];}
int main(){int n;if(scanf("%d",&n)!=1)return 0;for(int i=1;i<=n;i++){scanf("%lld",&a[i]);idx[i]=i;}sort(idx+1,idx+n+1,cmp);for(int i=1;i<=n;i++)printf("%d\n",idx[i]);return 0;}
