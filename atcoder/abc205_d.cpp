#include <cstdio>
typedef long long ll;
int main(){int n,q;scanf("%d%d",&n,&q);ll a[100005];for(int i=0;i<n;i++)scanf("%lld",&a[i]);for(int t=0;t<q;t++){ll k;scanf("%lld",&k);ll lo=1,hi=(ll)2e18;while(lo<hi){ll mid=lo+(hi-lo)/2;int l=0,r=n;while(l<r){int mm=(l+r)/2;if(a[mm]<=mid)l=mm+1;else r=mm;}ll cnt=l;if(mid-cnt>=k)hi=mid;else lo=mid+1;}printf("%lld\n",lo);}return 0;}
