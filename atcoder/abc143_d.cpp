#include <cstdio>
#include <algorithm>
int main(){int n;scanf("%d",&n);int l[2005];for(int i=0;i<n;i++)scanf("%d",&l[i]);std::sort(l,l+n);long long ans=0;for(int i=0;i<n;i++)for(int j=i+1;j<n;j++){int lim=l[i]+l[j];int lo=j+1,hi=n;while(lo<hi){int mid=(lo+hi)/2;if(l[mid]<lim)lo=mid+1;else hi=mid;}ans+=lo-(j+1);}printf("%lld\n",ans);return 0;}
