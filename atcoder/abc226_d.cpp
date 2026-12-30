#include <cstdio>
#include <set>
#include <utility>
#include <cstdlib>
typedef long long ll;
ll gcd2(ll a,ll b){while(b){ll t=a%b;a=b;b=t;}return a;}
int main(){int n;scanf("%d",&n);ll x[505],y[505];for(int i=0;i<n;i++)scanf("%lld%lld",&x[i],&y[i]);std::set<std::pair<ll,ll> > st;for(int i=0;i<n;i++)for(int j=0;j<n;j++){if(i==j)continue;ll dx=x[j]-x[i],dy=y[j]-y[i];ll g=gcd2(llabs(dx),llabs(dy));st.insert(std::make_pair(dx/g,dy/g));}printf("%d\n",(int)st.size());return 0;}
