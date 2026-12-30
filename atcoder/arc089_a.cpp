#include <cstdio>
static long long myabs(long long v){return v<0?-v:v;}
int main(){int n;if(scanf("%d",&n)!=1)return 0;long long pt=0,px=0,py=0;bool ok=true;
 for(int i=0;i<n;i++){long long t,x,y;scanf("%lld %lld %lld",&t,&x,&y);
  long long dt=t-pt,d=myabs(x-px)+myabs(y-py);
  if(d>dt||((dt-d)%2))ok=false;
  pt=t;px=x;py=y;}
 printf("%s\n",ok?"Yes":"No");return 0;}
