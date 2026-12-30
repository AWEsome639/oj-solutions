#include <cstdio>
int main(){int n;long long t;if(scanf("%d %lld",&n,&t)!=2)return 0;long long prev,tot=0;
 scanf("%lld",&prev);long long start=prev,end=prev+t;
 for(int i=1;i<n;i++){long long a;scanf("%lld",&a);
  if(a<=end){end=a+t;} else {tot+=end-start;start=a;end=a+t;}
 }
 tot+=end-start;printf("%lld\n",tot);return 0;}
