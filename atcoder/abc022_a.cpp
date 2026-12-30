#include <cstdio>
int main(){int n;long long s,t,w;if(scanf("%d %lld %lld",&n,&s,&t)!=3)return 0;
 scanf("%lld",&w);int cnt=0;if(w>=s&&w<=t)cnt++;
 for(int i=1;i<n;i++){long long a;scanf("%lld",&a);w+=a;if(w>=s&&w<=t)cnt++;}
 printf("%d\n",cnt);return 0;}
