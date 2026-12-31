#include <cstdio>
int main(){ int k,t; if(scanf("%d %d",&k,&t)!=2) return 0;
 int m=0; for(int i=0;i<t;i++){ int a; scanf("%d",&a); if(a>m) m=a; }
 int ans = 2*m - k - 1; if(ans<0) ans=0; printf("%d\n",ans); return 0;}
