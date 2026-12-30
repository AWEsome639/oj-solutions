#include <cstdio>
#include <algorithm>
#include <vector>
int main(){int n,m;if(scanf("%d %d",&n,&m)!=2)return 0;std::vector<long long>a(n);for(int i=0;i<n;i++)scanf("%lld",&a[i]);
std::sort(a.begin(),a.end());
int k=2*m-n; /* number of single-toast plates, take largest k */
long long ans=0;for(int i=n-k;i<n;i++)ans+=a[i]*a[i];
int lo=0,hi=n-k-1;while(lo<=hi){long long s=a[lo]+a[hi];ans+=s*s;lo++;hi--;}
printf("%lld\n",ans);return 0;}
