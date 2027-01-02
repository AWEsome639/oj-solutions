
#include <bits/stdc++.h>
using namespace std;
int main(){int N;long long L;if(scanf("%d %lld",&N,&L)!=2)return 0;
long long ans=0;for(int i=0;i<N;i++){long long a;char b[4];scanf("%lld %s",&a,b);
 if(b[0]=='E')ans=max(ans,L-a);else ans=max(ans,a);}
printf("%lld\n",ans);return 0;}
