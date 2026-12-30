#include <cstdio>
int main(){int h,w,n;scanf("%d %d %d",&h,&w,&n);int best=1<<30;
for(int r=0;r<=h;r++)for(int c=0;c<=w;c++){int cells=r*w+c*h-r*c;if(cells>=n&&r+c<best)best=r+c;}
printf("%d\n",best);}
