#include <cstdio>
#include <set>
#include <utility>
typedef long long ll;
int main(){int n;scanf("%d",&n);static ll x[2005],y[2005];std::set<std::pair<ll,ll> > st;for(int i=0;i<n;i++){scanf("%lld%lld",&x[i],&y[i]);st.insert(std::make_pair(x[i],y[i]));}long long ans=0;for(int i=0;i<n;i++)for(int j=0;j<n;j++){if(x[i]<x[j]&&y[i]<y[j]){if(st.count(std::make_pair(x[i],y[j]))&&st.count(std::make_pair(x[j],y[i])))ans++;}}printf("%lld\n",ans);return 0;}
