#include <bits/stdc++.h>
using namespace std;
struct P{long long x,y;};
int main(){int t;if(scanf("%d",&t)!=1)return 0;string out;out.reserve(1<<20);char buf[64];while(t--){int n;if(scanf("%d",&n)!=1)break;vector<P> v(n);for(int i=0;i<n;i++)scanf("%lld %lld",&v[i].x,&v[i].y);sort(v.begin(),v.end(),[](const P&a,const P&b){if(a.x!=b.x)return a.x<b.x;return a.y>b.y;});for(int i=0;i<n;i++){int l=sprintf(buf,"%lld %lld\n",v[i].x,v[i].y);out.append(buf,l);if(out.size()>(1u<<20)){fwrite(out.data(),1,out.size(),stdout);out.clear();}}}if(!out.empty())fwrite(out.data(),1,out.size(),stdout);return 0;}
