#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){int N;ll T;if(scanf("%d %lld",&N,&T)!=2)return 0;ll ans=0,cur=0;
 for(int i=0;i<N;i++){ll a;scanf("%lld",&a);if(a>=cur){ans+=a-cur;cur=a+100;}}
 if(cur<T)ans+=T-cur;
 printf("%lld\n",ans);return 0;}
