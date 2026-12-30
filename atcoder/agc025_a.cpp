#include <cstdio>
int ds(int x){int s=0;while(x){s+=x%10;x/=10;}return s;}
int main(){int n;scanf("%d",&n);int best=1<<30;
for(int a=1;a<n;a++){int s=ds(a)+ds(n-a);if(s<best)best=s;}
printf("%d\n",best);return 0;}
