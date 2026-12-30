#include <cstdio>
#include <algorithm>
#include <vector>
using namespace std;
int main(){int n;long long K,T;if(scanf("%d %lld %lld",&n,&K,&T)!=3)return 0;vector<long long> a(n);for(int i=0;i<n;i++)scanf("%lld",&a[i]);sort(a.begin(),a.end());long long cur=0,cnt=0;for(int i=0;i<n;i++){long long s=a[i];if(s>T+K)break;if(s>cur){long long add=(s-cur+K-1)/K;cnt+=add;cur+=add*K;}if(s+K>cur)cur=s+K;}if(cur<T){cnt+=(T-cur+K-1)/K;}printf("%lld\n",cnt);return 0;}
