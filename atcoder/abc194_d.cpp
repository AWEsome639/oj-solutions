#include <cstdio>
int main(){int n;if(scanf("%d",&n)!=1)return 0;double h=0;
for(int i=1;i<n;i++)h+=1.0/i;printf("%.11f\n",n*h);return 0;}
