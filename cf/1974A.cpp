#include <bits/stdc++.h>
using namespace std;
int main(){int t;if(scanf("%d",&t)!=1)return 0;while(t--){long long x,y;scanf("%lld %lld",&x,&y);long long s=(y+1)/2;long long freec=s*15-4*y;long long ans=s;if(x>freec)ans+=(x-freec+14)/15;printf("%lld\n",ans);}return 0;}
